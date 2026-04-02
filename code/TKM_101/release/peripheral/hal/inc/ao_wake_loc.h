#ifndef __AO_WAKE_LOC_H__
#define __AO_WAKE_LOC_H__

#include <stdint.h>

#define RTC_CSR                    (0x00)
#define RTC_MCU0PWR                (0x04)
#define RTC_MCU1PWR                (0x08)
#define RTC_BBUPWR                 (0x0c)
#define RTC_WAKEUP                 (0x10)
#define RTC_TIMER0                 (0x14)
#define RTC_TIMER1                 (0x18)
#define RTC_RCCAL                  (0x1c)
#define RTC_CALDATA                (0x20)
#define RTC_GPIO0                  (0x24)
#define RTC_GPIO1                  (0x28)
#define RTC_QSPI                   (0x2c)
#define RTC_RCCONF                 (0x30)
#define SYSCTRL_AO_PMU_CTRL        (0x44)
#define SYSCTRL_AO_CTRL25          (0xa4)
#define SYSCTRL_AO_CTRL26          (0xa8)
#define SYSCTRL_AO_CTRL27          (0xac)
#define RTC_NVRAM                  (0x100)
#define SYSCTRL_AO_CTRL29          (0x104) /** 载波侦听使能标志 */

#define SYSCTRL_AO_CTRL16          (0x80)
#define SYSCTRL_AO_QSPI_CTRL       (0x2c)
#define SYSCTRL_AO_PMU_CTRL        (0x44)

#define RTC_SPECIAL_WORD           0xaaa00000
// RTC_MCU0PWR
#define RTC_MCU0PWR_SLEEP          0x00000001
#define RTC_MCU0PWR_WAKEUP         0x00000002
// RTC_MCU1PWR
#define RTC_MCU1PWR_SLEEP          0x00000001
#define RTC_MCU1PWR_WAKEUP         0x00000002
// RTC_BBUPWR
#define RTC_BBUPWR_SLEEP           0x00000001
#define RTC_BBUPWR_PWRCTRL_MASK    0x00000002
// RTC_WAKEUP
#define RTC_WAKEUP_GPIOSOURCE_MASK 0x000000FF
#define RTC_WAKEUP_FILTDIV_MASK    0x00FFFF00
#define RTC_WAKEUP_EXT_WAKEUP_EN   0x01000000
#define RTC_WAKEUP_EXT_WAKEUP_HIGH 0x02000000
#define RTC_WAKEUP_MSU0_TIMER_EN   0x04000000
#define RTC_WAKEUP_MSU1_TIMER_EN   0x08000000
// RTC_CAL
#define RTC_RCCAL_EN               0x00000001
/*zt copy*/
// RTC_CAL
#define RTC_RCCAL_CLK32M_EN        0x00400000
#define RTC_RCCAL_DONE             0x00200000
#define RTC_RCCAL_COUNTER_MASK     0x001FFFFE
#define RTC_RCCAL_COUNTER_POS      1

// RTC_GPIO0
#define RTC_GPIO_IE_MASK           0xFFFF0000
#define RTC_GPIO_I_MASK            0x0000FFFF
// RTC_GPIO1
#define RTC_GPIO_REN_MASK          0xFFFF0000
#define RTC_GPIO_OEN_MASK          0x0000FFFF

#define WAKEUP_SRC_TMR             (0)
#define WAKEUP_SRC_GPIO_LOW        (1)
#define WAKEUP_SRC_GPIO_HIGH       (2)
#define WAKEUP_SRC_MCU             (3)

void msu0_sleep(uint32_t type, uint32_t value);
void msu0_wakeup(void);
// void msu1_sleep(uint32_t type, uint32_t value, uint8_t gpio_direction, uint8_t gpio_value);
void msu1_wakeup(void);

void    ao_wakeup_mode_config(void);
void    ao_wakeup_onoff_config(uint8_t work_mode);
uint8_t ao_wakeup_onoff_check(void);
void    ao_wakeup_id_config(uint32_t wake_sig_id);
void    ao_wakeup_carrier_freq_set(uint32_t freq);
void    ao_wakeup_bcnscan_timeout_config(uint32_t scan_bcn_timeout);

uint32_t wakeup_time_value_cal(uint32_t set_time);

void     ao_rtc_write_nvram(uint16_t addr, uint32_t value);
uint32_t ao_rtc_read_nvram(uint16_t addr);

void    bbu_sleep(void);
void    ao_wireless_wakeup_check(void);
void    ao_scanbcn_success(void);
uint8_t ao_scanbcn_timeout(void);

#endif
