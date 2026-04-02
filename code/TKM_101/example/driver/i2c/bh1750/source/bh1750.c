#include "bh1750.h"
#include "tk_delay.h"
#include <string.h>

static int bh1750_write_cmd(uint8_t cmd)
{
    if (SUCCESS != i2c_start(I2C_BH1750, BH1750_ADDR, I2C_WRITE))
        return -1;
    if (SUCCESS != i2c_write_onebyte(I2C_BH1750, cmd))
        return -1;
    if (SUCCESS != i2c_stop(I2C_BH1750))
        return -1;

    return 0;
}

static int bh1750_read_value(uint16_t *value)
{
    uint8_t  lx_buf[2] = {0};
    uint16_t lx_tmp    = 0;
    if (SUCCESS != i2c_start(I2C_BH1750, BH1750_ADDR, I2C_READ))
        return -1;
    if (SUCCESS != i2c_read(I2C_BH1750, lx_buf, 2))
        return -1;
    if (SUCCESS != i2c_stop(I2C_BH1750))
        return -1;
    lx_tmp = lx_buf[0];
    lx_tmp = (lx_tmp << 8) + lx_buf[1];
    memcpy(value, &lx_tmp, 2);
    return 0;
}

void bh1750_init(void)
{
    sysctrl_gpiomux_set(GPIO_A1, IO_I2C0_SCL);
    sysctrl_gpiomux_set(GPIO_A0, IO_I2C0_SDA);
    i2c_init(I2C_BH1750, 100000);

    bh1750_write_cmd(BH1750_POWER_DOWN);
    tk_delay_ms(200);
}

float bh1750_read_light(void)
{
    uint16_t lx_value = 0;
    bh1750_write_cmd(BH1750_POWER_ON);
    bh1750_write_cmd(BH1750_ONE_H_RES_MODE);
    tk_delay_ms(200);
    bh1750_read_value(&lx_value);
    return (float)lx_value/1.2f;
}
