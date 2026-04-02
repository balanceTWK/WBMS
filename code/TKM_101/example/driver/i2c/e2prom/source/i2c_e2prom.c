#include "i2c_e2prom.h"

#define RETRY_TIMES 1000

/* I2C e2prom table */
static const struct i2c_e2prom_params i2c_e2prom_table[I2C_E2PROM_MAX] = {
    {400000,  E2PROM_ADDR_8BIT,  8, 1,  256, "24C02"},
    {400000,  E2PROM_ADDR_8BIT,  8, 2,  512, "24C04"},
    {400000,  E2PROM_ADDR_8BIT, 16, 4, 1024, "24C08"},
    {400000,  E2PROM_ADDR_8BIT, 16, 8, 2048, "24C16"},
    {400000, E2PROM_ADDR_16BIT,  8, 1, 4096, "24C32"},
    {400000, E2PROM_ADDR_16BIT, 32, 1, 8192, "24C64"},
};

static I2C_TypeDef *i2c_e2prom_module    = I2C_E2PROM;
static uint8_t      i2c_e2prom_device    = 0xA0;
static uint8_t      i2c_e2prom_addr_len  = E2PROM_ADDR_8BIT;
static uint8_t      i2c_e2prom_block_len = 4;
static uint16_t     i2c_e2prom_page_len  = 16;
static uint16_t     i2c_e2prom_chip_len  = 1024;

void i2c_e2prom_select(I2C_TypeDef *I2Cx, uint8_t device, uint8_t chip)
{
    if (I2Cx == I2C0 || I2Cx == I2C1)
    {
        i2c_e2prom_module = I2Cx;
        i2c_e2prom_device = device;
        if (chip < I2C_E2PROM_MAX)
        {
            i2c_e2prom_addr_len  = i2c_e2prom_table[chip].addr_len;
            i2c_e2prom_page_len  = i2c_e2prom_table[chip].page_size;
            i2c_e2prom_block_len = i2c_e2prom_table[chip].block_num;
            i2c_e2prom_chip_len  = i2c_e2prom_table[chip].chip_size;

            i2c_init(I2Cx, i2c_e2prom_table[chip].clock);
        }
    }
}

static uint8_t eeprom_wait_work(void)
{
    int i;

    for (i = 0; i < RETRY_TIMES; i++)
    {
        if (i2c_start(i2c_e2prom_module, i2c_e2prom_device, I2C_WRITE))
            break;
        i2c_stop(i2c_e2prom_module);
    }
    if (i == RETRY_TIMES)
        return ERROR;
    i2c_stop(i2c_e2prom_module);
    return SUCCESS;
}

uint8_t i2c_e2prom_read(uint32_t addr, uint8_t *pdata, uint32_t len)
{
    do {
        uint8_t device_select_code = i2c_e2prom_device;

        if (i2c_e2prom_block_len > 1)
        {
            device_select_code |= (addr >> i2c_e2prom_addr_len) << 1;
        }
        if (i2c_start(i2c_e2prom_module, device_select_code, I2C_WRITE)
            == ERROR)
            break;
        if (i2c_e2prom_addr_len == E2PROM_ADDR_16BIT)
        {
            if (i2c_write_onebyte(i2c_e2prom_module, addr >> 8) == ERROR)
                break;
            if (i2c_write_onebyte(i2c_e2prom_module, addr) == ERROR)
                break;
        }
        else if (i2c_e2prom_addr_len == E2PROM_ADDR_8BIT)
        {
            if (i2c_write_onebyte(i2c_e2prom_module, addr) == ERROR)
                break;
        }
        if (i2c_start(i2c_e2prom_module, device_select_code, I2C_READ) == ERROR)
            break;
        if (i2c_read(i2c_e2prom_module, pdata, len) == ERROR)
            break;
        i2c_stop(i2c_e2prom_module);
        return SUCCESS;
    } while (0);
    i2c_stop(i2c_e2prom_module);
    return ERROR;
}

static uint8_t i2c_e2prom_pagewrite(uint32_t addr, uint8_t *pdata, uint32_t len)
{
    do {
        uint8_t device_select_code = i2c_e2prom_device;

        if (i2c_e2prom_block_len > 1)
        {
            device_select_code |= (addr >> i2c_e2prom_addr_len) << 1;
        }
        if (i2c_start(i2c_e2prom_module, device_select_code, I2C_WRITE)
            == ERROR)
            break;
        if (i2c_e2prom_addr_len == E2PROM_ADDR_16BIT)
        {
            if (i2c_write_onebyte(i2c_e2prom_module, addr >> 8) == ERROR)
                break;
            if (i2c_write_onebyte(i2c_e2prom_module, addr) == ERROR)
                break;
        }
        else if (i2c_e2prom_addr_len == E2PROM_ADDR_8BIT)
        {
            if (i2c_write_onebyte(i2c_e2prom_module, addr) == ERROR)
                break;
        }
        while (len)
        {
            if (i2c_write_onebyte(i2c_e2prom_module, *pdata++) == ERROR)
                break;
            len--;
        }
        if (len)
            break;
        i2c_stop(i2c_e2prom_module);
        return eeprom_wait_work();
    } while (0);
    i2c_stop(i2c_e2prom_module);
    return ERROR;
}

uint8_t i2c_e2prom_write(uint32_t start, uint8_t *src, uint32_t size)
{
    int               i;
    volatile uint32_t eep_addr;
    uint32_t          more_pagenum, more_bytenum;
    uint32_t          curpage_remain;
    uint16_t          eeprom_pagesize = i2c_e2prom_page_len;

    do {
        if (start + size > i2c_e2prom_chip_len)
            break;
        eep_addr = start;
        curpage_remain =
            eeprom_pagesize
            - (start % eeprom_pagesize);   // cur page remain unwrite size
        if (size <= curpage_remain)
        {
            curpage_remain = size;
            more_pagenum   = 0;
            more_bytenum   = 0;
        }
        else
        {
            size -= curpage_remain;
            more_pagenum = size / eeprom_pagesize;
            more_bytenum = size % eeprom_pagesize;
        }
        if (curpage_remain)
        {
            if (i2c_e2prom_pagewrite(eep_addr, src, curpage_remain) == 0)
                break;
            src += curpage_remain;
            eep_addr += curpage_remain;
        }
        for (i = 0; i < more_pagenum; i++)
        {
            if (i2c_e2prom_pagewrite(eep_addr, src, eeprom_pagesize) == 0)
                break;
            src += eeprom_pagesize;
            eep_addr += eeprom_pagesize;
        }
        if (i != more_pagenum)
            break;
        if (more_bytenum)
        {
            if (i2c_e2prom_pagewrite(eep_addr, src, more_bytenum) == 0)
                break;
        }
        return SUCCESS;
    } while (0);
    return ERROR;
}
