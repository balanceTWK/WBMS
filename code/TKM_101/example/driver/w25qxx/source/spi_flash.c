#include "spi_flash.h"
#include "tk_printf.h"
#include "tk_delay.h"

/* SPI flash table */
static const struct spi_flash_params spi_flash_table[] = {
    {0XEF12, 256, 16, 16,  8,   "W25Q40"},
    {0XEF13, 256, 16, 16, 16,   "W25Q80"},
    {0XEF14, 256, 16, 16, 32,   "W25Q16"},
    {0XEF15, 256, 16, 16, 64,   "W25Q32"},
    {0XC805, 256, 16, 16,  8, "GD25LD40"}
};

static SPI_TypeDef *spi_flash_module = SPI_FLASH;
static uint8_t      spi_flash_cs     = GPIO_B3;

void spi_flash_select(SPI_TypeDef *SPIx, uint8_t gpio)
{
    if (SPIx == SPI0 || SPIx == SPI1)
    {
        spi_flash_module = SPIx;
        spi_flash_cs     = gpio;
    }
}

void spi_flash_cs_low(void)
{
    gpio_pin_write(spi_flash_cs, GPIO_PIN_RESET); /* cs pin low */
}

void spi_flash_cs_high(void)
{
    gpio_pin_write(spi_flash_cs, GPIO_PIN_SET); /* cs pin high */
}

/*
 * Probe the SPI flash info.
 * - Send Release Pown-down to avoid the dummy bytes: 0xff
 * - Get Manufacterer and Device ID
 */
void spi_flash_probe(void)
{
    uint16_t                       id, i, entry_num;
    const struct spi_flash_params *params;
    uint32_t                       page_size, sector_size, block_size, chip_size;

    /* 0x90: Manufacturer ID, Device ID */
    id = spi_flash_read_device_id();

    /* 0x48: Manufacturer ID, Memory Type, Capacity */
    spi_flash_read_jedec_id();

    /* 0x9f: Unique ID */
    spi_flash_read_unique_id();

    entry_num = sizeof(spi_flash_table) / sizeof(struct spi_flash_params);

    for (i = 0; i < entry_num; i++)
    {
        params = &spi_flash_table[i];

        if (params->id == id)
            break;
    }

    if (i == entry_num)
    {
        tk_printf("Unknown Flash ID 0x%04x\n", id);

        return;
    }

    page_size   = params->page_size;
    sector_size = page_size * params->pages_per_sector;
    block_size  = sector_size * params->sectors_per_block;
    chip_size   = block_size * params->nr_blocks;

    tk_printf("Probed flash:\n");
    tk_printf("%s[%dKB], ID = 0x%04x, %d-bytes page, %d-KB sector, %d-KB block\n", params->name,
              chip_size / 1024, id, page_size, sector_size / 1024, block_size / 1024);
}

/*
 * Erases the specified FLASH sector.
 *
 * - sector_addr
 *   address of the sector to erase.
 */
void spi_flash_erase_sector(uint32_t sector_addr)
{
    /* Send write enable instruction */
    spi_flash_write_enable();

    /* Select the FLASH: Chip Select low */
    spi_flash_cs_low();

    /* Send Sector Erase instruction */
    spi_flash_send_byte(FLASH_SECTOR_ERASE);

    /* Send sector_addr high 8-bit address byte */
    spi_flash_send_byte((sector_addr & 0xFF0000) >> 16);
    /* Send sector_addr medium 8-bit address byte */
    spi_flash_send_byte((sector_addr & 0xFF00) >> 8);
    /* Send sector_addr low 8-bit address byte */
    spi_flash_send_byte(sector_addr & 0xFF);

    /* Deselect the FLASH: Chip Select high */
    spi_flash_cs_high();

    /* Wait the end of Flash writing */
    spi_flash_wait_write_end();
}

/*
 * Erases the specified FLASH 32KB block.
 *
 * - block_addr
 *   address of the 32KB block to erase.
 */
void spi_flash_erase_block_32kb(uint32_t block_addr)
{
    /* Send write enable instruction */
    spi_flash_write_enable();

    /* Select the FLASH: Chip Select low */
    spi_flash_cs_low();

    /* Send 32KB Block Erase instruction */
    spi_flash_send_byte(FLASH_BLOCK_ERASE_32KB);

    /* Send sector_addr high 8-bit address byte */
    spi_flash_send_byte((block_addr & 0xFF0000) >> 16);
    /* Send sector_addr medium 8-bit address byte */
    spi_flash_send_byte((block_addr & 0xFF00) >> 8);
    /* Send sector_addr low 8-bit address byte */
    spi_flash_send_byte(block_addr & 0xFF);

    /* Deselect the FLASH: Chip Select high */
    spi_flash_cs_high();

    /* Wait the end of Flash writing */
    spi_flash_wait_write_end();
}

/*
 * Erases the specified FLASH 64KB block.
 *
 * - block_addr
 *   address of the 64KB block to erase.
 */
void spi_flash_erase_block_64kb(uint32_t block_addr)
{
    /* Send write enable instruction */
    spi_flash_write_enable();

    /* Select the FLASH: Chip Select low */
    spi_flash_cs_low();

    /* Send 32KB Block Erase instruction */
    spi_flash_send_byte(FLASH_BLOCK_ERASE_64KB);

    /* Send sector_addr high 8-bit address byte */
    spi_flash_send_byte((block_addr & 0xFF0000) >> 16);
    /* Send sector_addr medium 8-bit address byte */
    spi_flash_send_byte((block_addr & 0xFF00) >> 8);
    /* Send sector_addr low 8-bit address byte */
    spi_flash_send_byte(block_addr & 0xFF);

    /* Deselect the FLASH: Chip Select high */
    spi_flash_cs_high();

    /* Wait the end of Flash writing */
    spi_flash_wait_write_end();
}

/* Erases the entire FLASH. */
void spi_flash_erase_chip(void)
{
    /* Send write enable instruction */
    spi_flash_write_enable();

    /* Select the FLASH: Chip Select low */
    spi_flash_cs_low();

    /* Send Chip Erase instruction */
    spi_flash_send_byte(FLASH_CHIP_ERASE);

    /* Deselect the FLASH: Chip Select high */
    spi_flash_cs_high();

    /* Wait the end of Flash writing */
    spi_flash_wait_write_end();
}

/*
 * Writes more than one byte to the FLASH with a single WRITE cycle
 * (Page WRITE sequence).
 *
 * - src_addr
 *   pointer to the buffer containing the data to be written to the FLASH.
 *
 * - des_addr
 *   FLASH's internal address to write to.
 *
 * - size
 *   number of bytes to write to the FLASH, must be equal or less than
 *   "FLASH_PAGESIZE" value.
 */
void spi_flash_write_page(uint8_t *src_addr, uint32_t des_addr, uint32_t size)
{
    /* Send write enable instruction */
    spi_flash_write_enable();

    /* Select the FLASH: Chip Select low */
    spi_flash_cs_low();

    /* Send Page Program instruction */
    spi_flash_send_byte(FLASH_PAGE_PROGRAM);

    /* Send des_addr high 8-bit address byte to write to */
    spi_flash_send_byte((des_addr & 0xFF0000) >> 16);
    /* Send des_addr medium 8-bit address byte to write to */
    spi_flash_send_byte((des_addr & 0xFF00) >> 8);
    /* Send des_addr low 8-bit address byte to write to */
    spi_flash_send_byte(des_addr & 0xFF);

    /* while there is data to be written on the FLASH */
    while (size--)
    {
        /* Send the current byte */
        spi_flash_send_byte(*src_addr);

        /* Point on the next byte to be written */
        src_addr++;
    }

    /* Deselect the FLASH: Chip Select high */
    spi_flash_cs_high();

    /* Wait the end of Flash writing */
    spi_flash_wait_write_end();
}

/*
 * Writes block of data to the FLASH. In this function, the number of
 * WRITE cycles are reduced, using Page WRITE sequence.
 *
 * - src_addr
 *   pointer to the buffer containing the data to be written to the FLASH.
 *
 * - des_addr
 *   FLASH's internal address to write to.
 *
 * - size
 *   number of bytes to write to the FLASH.
 */
void spi_flash_write_buffer(uint8_t *src_addr, uint32_t des_addr, uint32_t size)
{
    uint32_t pages_num = 0, bytes_num = 0, offset = 0, count = 0, temp = 0;

    /* Used space bytes offset in the page */
    offset    = des_addr % FLASH_PAGESIZE;
    /* Remained space bytes count in the page */
    count     = FLASH_PAGESIZE - offset;
    /* Number of pages to write */
    pages_num = size / FLASH_PAGESIZE;
    /* Reamained number of bytes to write */
    bytes_num = size % FLASH_PAGESIZE;

    if (offset == 0)
    {
        /* des_addr is FLASH_PAGESIZE aligned */
        if (pages_num == 0)
        {
            /* size < FLASH_PAGESIZE */
            spi_flash_write_page(src_addr, des_addr, size);
        }
        else
        {
            /* size > FLASH_PAGESIZE */
            while (pages_num--)
            {
                /* repat writing pages */
                spi_flash_write_page(src_addr, des_addr, FLASH_PAGESIZE);
                des_addr += FLASH_PAGESIZE;
                src_addr += FLASH_PAGESIZE;
            }

            /* write remained bytes */
            spi_flash_write_page(src_addr, des_addr, bytes_num);
        }
    }
    else
    {
        /* des_addr is not FLASH_PAGESIZE aligned  */
        if (pages_num == 0)
        {
            /* size < FLASH_PAGESIZE */
            if (bytes_num > count)
            {
                /* (size + offset) > FLASH_PAGESIZE */
                temp = bytes_num - count;

                /* fill the remained space in the page */
                spi_flash_write_page(src_addr, des_addr, count);
                des_addr += count;
                src_addr += count;

                /* write remained single bytes */
                spi_flash_write_page(src_addr, des_addr, temp);
            }
            else
            {
                spi_flash_write_page(src_addr, des_addr, size);
            }
        }
        else
        {
            /* size > FLASH_PAGESIZE */
            size -= count;
            pages_num = size / FLASH_PAGESIZE;
            bytes_num = size % FLASH_PAGESIZE;

            /* fill the remained space in the 1st page */
            spi_flash_write_page(src_addr, des_addr, count);
            des_addr += count;
            src_addr += count;

            /* repat writing pages */
            while (pages_num--)
            {
                spi_flash_write_page(src_addr, des_addr, FLASH_PAGESIZE);
                des_addr += FLASH_PAGESIZE;
                src_addr += FLASH_PAGESIZE;
            }

            /* write remained single bytes */
            if (bytes_num != 0)
            {
                spi_flash_write_page(src_addr, des_addr, bytes_num);
            }
        }
    }
}

/*
 * Reads a block of data from the FLASH.
 *
 * - des_addr
 *   pointer to the buffer that receives the data read from the FLASH.
 *
 * - src_addr
 *   FLASH's internal address to read from.
 *
 * - size
 *   number of bytes to read from the FLASH.
 */
void spi_flash_read_buffer(uint8_t *des_addr, uint32_t src_addr, uint32_t size)
{
    /* Select the FLASH: Chip Select low */
    spi_flash_cs_low();

    /* Send Read Data instruction */
    spi_flash_send_byte(FLASH_READ_DATA);

    /* Send src_addr high 8-bit address byte to read from */
    spi_flash_send_byte((src_addr & 0xFF0000) >> 16);
    /* Send src_addr medium 8-bit address byte to read from */
    spi_flash_send_byte((src_addr & 0xFF00) >> 8);
    /* Send src_addr low 8-bit address byte to read from */
    spi_flash_send_byte(src_addr & 0xFF);

    /* while there is data to be read */
    while (size--)
    {
        /* Read a byte from the FLASH */
        *des_addr = spi_flash_read_byte();

        /* Point to the next location where the byte read will be saved */
        des_addr++;
    }

    /* Deselect the FLASH: Chip Select high */
    spi_flash_cs_high();
}

/*
 * Drive FLASH to power-down state.
 */
void spi_flash_power_down(void)
{
    /* Select the FLASH: Chip Select low */
    spi_flash_cs_low();

    /* Send Power-down instruction */
    spi_flash_send_byte(FLASH_POWER_DOWN);

    /* Deselect the FLASH: Chip Select high */
    spi_flash_cs_high();

    /* Insert tDP delay */
    tk_delay_ms(1);
}

/*
 * Release FLASH from power-down state.
 */
void spi_flash_release_powerdown(void)
{
    /* Select the FLASH: Chip Select low */
    spi_flash_cs_low();

    /* Send Power-down instruction */
    spi_flash_send_byte(FLASH_RELEASE_POWERDOWN);

    /* Deselect the FLASH: Chip Select high */
    spi_flash_cs_high();

    /* Insert tRES1 delay */
    tk_delay_ms(1);
}

/*
 * Reads FLASH Manufacturer and Device ID.
 */
uint16_t spi_flash_read_device_id(void)
{
    uint32_t temp = 0, temp0 = 0, temp1 = 0;

    /* Select the FLASH: Chip Select low */
    spi_flash_cs_low();

    /* Send Read ID instruction */
    spi_flash_send_byte(FLASH_READ_DEVICE_ID);

    /* Send 24-bit address - 0x000000 */
    spi_flash_send_byte(0x00);
    spi_flash_send_byte(0x00);
    spi_flash_send_byte(0x00);

    /* Read Manufacturer ID */
    temp0 = spi_flash_read_byte();

    /* Read Device ID */
    temp1 = spi_flash_read_byte();

    /* Deselect the FLASH: Chip Select high */
    spi_flash_cs_high();

    tk_printf("Manufacturer ID: 0x%02x, Device ID: 0x%02x\n", temp0, temp1);

    temp = (temp0 << 8) | temp1;

    return temp;
}

/*
 * Reads FLASH Unique ID Number.
 */
uint64_t spi_flash_read_unique_id(void)
{
    uint64_t temp  = 0;
    uint32_t temp0 = 0, temp1 = 0;
    int8_t   i = 0;

    /* Select the FLASH: Chip Select low */
    spi_flash_cs_low();

    /* Send Read ID instruction */
    spi_flash_send_byte(FLASH_READ_UNIQUE_ID);

    /* Send 4 dummy bytes */
    spi_flash_send_byte(FLASH_DUMMY_BYTE);
    spi_flash_send_byte(FLASH_DUMMY_BYTE);
    spi_flash_send_byte(FLASH_DUMMY_BYTE);
    spi_flash_send_byte(FLASH_DUMMY_BYTE);

    /* Read High 32-bits of ID Number */
    for (i = 3; i >= 0; i--)
        temp0 |= (uint32_t)spi_flash_read_byte() << (i * 8);

    /* Read Low 32-bits of ID Number */
    for (i = 3; i >= 0; i--)
        temp1 |= (uint32_t)spi_flash_read_byte() << (i * 8);

    /* Deselect the FLASH: Chip Select high */
    spi_flash_cs_high();

    temp = ((uint64_t)temp0 << 32) | temp1;

    tk_printf("Unique ID: 0x%16llx (MSB-32: 0x%08x, LSB-32: 0x%08x)\n", temp, temp0, temp1);

    return temp;
}

/*
 * Reads FLASH JEDEC ID.
 */
uint32_t spi_flash_read_jedec_id(void)
{
    uint32_t temp = 0, temp0 = 0, temp1 = 0, temp2 = 0;

    /* Select the FLASH: Chip Select low */
    spi_flash_cs_low();

    /* Send Read ID instruction */
    spi_flash_send_byte(FLASH_READ_JEDEC_ID);

    /* Read Manufacturer ID */
    temp0 = spi_flash_read_byte();

    /* Read Memory Type */
    temp1 = spi_flash_read_byte();

    /* Read Capacity */
    temp2 = spi_flash_read_byte();

    /* Deselect the FLASH: Chip Select high */
    spi_flash_cs_high();

    tk_printf("Manufacturer ID: 0x%02x, Memory Type: 0x%02x, "
              "Capacity: 0x%02x\n",
              temp0, temp1, temp2);

    temp = (temp0 << 16) | (temp1 << 8) | temp2;

    return temp;
}

/*
 * Initiates a read data byte (READ) sequence from the Flash.
 *
 * - src_addr
 *   FLASH's internal address to read from.
 *
 *   This is done by driving the /CS line low to select the device, then the READ
 *   instruction is transmitted followed by 3 bytes address. This function exit
 *   and keep the /CS line low, so the Flash still being selected. With this
 *   technique the whole content of the Flash is read with a single READ instruction.
 */
void spi_flash_start_readsequence(uint32_t src_addr)
{
    /* Select the FLASH: Chip Select low */
    spi_flash_cs_low();

    /* Send Read Data instruction */
    spi_flash_send_byte(FLASH_READ_DATA);

    /* Send src_addr high 8-bit address byte */
    spi_flash_send_byte((src_addr & 0xFF0000) >> 16);
    /* Send src_addr medium 8-bit address byte */
    spi_flash_send_byte((src_addr & 0xFF00) >> 8);
    /* Send src_addr low 8-bit address byte */
    spi_flash_send_byte(src_addr & 0xFF);
}

/*
 * Reads a byte from the SPI Flash.
 *
 * This function must be used only if the spi_flash_start_readsequence()
 * function has been previously called.
 */
uint8_t spi_flash_read_byte(void)
{
    return (spi_flash_send_byte(FLASH_DUMMY_BYTE));
}

/*
 * Sends a byte through the SPI interface and return the byte received
 * from the SPI bus.
 *
 * - byte
 *   byte to send.
 */
uint8_t spi_flash_send_byte(uint8_t byte)
{
    return spi_write_read_byte(spi_flash_module, byte);
}

/*
 * Sends a Half Word through the SPI interface and return the Half Word
 * received from the SPI bus.
 *
 * - half_word
 *   Half Word to send.
 */
uint16_t spi_flash_send_halfword(uint16_t half_word)
{
    return half_word;
}

/*
 * Enables the write access to the FLASH.
 */
void spi_flash_write_enable(void)
{
    /* Select the FLASH: Chip Select low */
    spi_flash_cs_low();

    /* Send Write Enable instruction */
    spi_flash_send_byte(FLASH_WRITE_ENABLE);

    /* Deselect the FLASH: Chip Select high */
    spi_flash_cs_high();
}

/*
 * Enables write the volatile values into the Status Register bits.
 */
void spi_flash_write_enable_vsr(void)
{
    /* Select the FLASH: Chip Select low */
    spi_flash_cs_low();

    /* Send Write Enable instruction */
    spi_flash_send_byte(FLASH_WRITE_ENABLE_VSR);

    /* Deselect the FLASH: Chip Select high */
    spi_flash_cs_high();
}

/*
 * Disable the write access to the FLASH.
 */
void spi_flash_write_disable(void)
{
    /* Select the FLASH: Chip Select low */
    spi_flash_cs_low();

    /* Send Write Enable instruction */
    spi_flash_send_byte(FLASH_WRITE_DISABLE);

    /* Deselect the FLASH: Chip Select high */
    spi_flash_cs_high();
}

/*
 * Non-volatile status register write.
 *
 * - Status Register-1
 *   SRP0, SEC, TB, BP2, BP1, BP0
 *
 * - Status Register-2
 *   CMP, LB3, LB2, LB1, QE, SRP1
 */
void spi_flash_write_sr(uint8_t s1, uint8_t s2)
{
    /* Send write enable instruction */
    spi_flash_write_enable();

    /* Select the FLASH: Chip Select low */
    spi_flash_cs_low();

    /* Send Write Status Register instruction */
    spi_flash_send_byte(FLASH_WRITE_SR);

    /* Send status register-1 value */
    spi_flash_send_byte(s1);

    /* Send status register-2 value */
    spi_flash_send_byte(s2);

    /* Deselect the FLASH: Chip Select high */
    spi_flash_cs_high();

    /* Wait the end of Flash writing */
    spi_flash_wait_write_end();
}

/*
 * Volatile status register write.
 *
 * - Status Register-1
 *   SRP0, SEC, TB, BP2, BP1, BP0
 *
 * - Status Register-2
 *   CMP, LB3, LB2, LB1, QE, SRP1
 */
void spi_flash_write_vsr(uint8_t s1, uint8_t s2)
{
    /* Send write enable instruction */
    spi_flash_write_enable_vsr();

    /* Select the FLASH: Chip Select low */
    spi_flash_cs_low();

    /* Send Write Status Register instruction */
    spi_flash_send_byte(FLASH_WRITE_SR);

    /* Send status register-1 value */
    spi_flash_send_byte(s1);

    /* Send status register-2 value */
    spi_flash_send_byte(s2);

    /* Deselect the FLASH: Chip Select high */
    spi_flash_cs_high();

    /* Wait the end of Flash writing */
    spi_flash_wait_write_end();
}

/*
 * Polls the status of the Write In Progress (WIP) flag in the FLASH's
 * status register and loop until write opertaion has completed.
 *
 * Status Register 1 (default: 0x00):
 *   BIT7  6     5    4    3    2    1    0
 *   SRP0  SEC   TB   BP2  BP1  BP0  WEL  BUSY
 *
 *   SRP0: default is 0, bit of register protect, user with WP
 *   TB, BP2, BP1, BP0: write protect set
 *   WEL : write enable latch
 *   BUSY: busy flag(1: busy, 0: idle)
 */
void spi_flash_wait_write_end(void)
{
    uint8_t flashstatus = 0;

    /* Select the FLASH: Chip Select low */
    spi_flash_cs_low();

    /* Send "Read Status Register" instruction */
    spi_flash_send_byte(FLASH_READ_SR1);

    /* Loop as long as the memory is busy with a write cycle */
    do
    {
        /* Send a dummy byte to generate the clock needed by the FLASH
        and put the value of the status register in FLASH_Status variable */
        flashstatus = spi_flash_send_byte(FLASH_DUMMY_BYTE);

    } while ((flashstatus & FLASH_WIP_FLAG) == SET); /* Write in progress */

    /* Deselect the FLASH: Chip Select high */
    spi_flash_cs_high();
}
