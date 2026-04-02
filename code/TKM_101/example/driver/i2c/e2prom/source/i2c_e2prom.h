#ifndef __I2C_E2PROM_H__
#define __I2C_E2PROM_H__
#include "tk8610_msu1.h"
#include "sysctrl_hal.h"
#include "i2c_hal.h"

#define I2C_E2PROM I2C0

enum
{
    E2PROM_ADDR_8BIT  = 8,
    E2PROM_ADDR_16BIT = 16,
};

enum
{
    I2C_E2PROM_24C02,
    I2C_E2PROM_24C04,
    I2C_E2PROM_24C08,
    I2C_E2PROM_24C16,
    I2C_E2PROM_24C32,
    I2C_E2PROM_24C64,
    I2C_E2PROM_MAX,
};

struct i2c_e2prom_params
{
    uint32_t    clock;
    uint16_t    addr_len;
    uint16_t    page_size;
    uint16_t    block_num;
    uint16_t    chip_size;
    const char *name;
};

void    i2c_e2prom_select(I2C_TypeDef *I2Cx, uint8_t device, uint8_t chip);
uint8_t i2c_e2prom_read(uint32_t addr, uint8_t *pdata, uint32_t len);
uint8_t i2c_e2prom_write(uint32_t addr, uint8_t *pdata, uint32_t len);

#endif
