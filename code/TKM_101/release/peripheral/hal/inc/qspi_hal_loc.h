

#ifndef __CADENCE_QSPI_H__
#define __CADENCE_QSPI_H__

#include <string.h>	 // string
#include <stddef.h>	 // standard
#include <stdint.h>	 // integer
#include <stdbool.h> // boolean

#define QSPI_REG_BASE ((void *)0xc30f0000U)

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int uint;

#define DIV_ROUND_UP(x, y)	 (((x) + ((y)-1)) / (y))
#define DIV_ROUND_DOWN(x, y) ((x) - ((x) % (y)))

#define readl(a)			 *((volatile uint32_t *)(a))
#define writel(c, p)		 (*(volatile unsigned int *)(p) = (c))
#define __arch_getb(a)		 (*(volatile unsigned char *)(a))
#define __arch_getw(a)		 (*(volatile unsigned short *)(a))
#define __arch_getl(a)		 (*(volatile unsigned int *)(a))

#define __arch_putb(v, a)	 (*(volatile unsigned char *)(a) = (v))
#define __arch_putw(v, a)	 (*(volatile unsigned short *)(a) = (v))
#define __arch_putl(v, a)	 (*(volatile unsigned int *)(a) = (v))
static __inline void __raw_readsl(unsigned long addr, void *data, int longlen)
{
	uint32_t *buf = (uint32_t *)data;
	while (longlen--)
		*buf++ = __arch_getl(addr);
}
static __inline void __raw_readsb(unsigned long addr, void *data, int bytelen)
{
	uint8_t *buf = (uint8_t *)data;
	while (bytelen--)
		*buf++ = __arch_getb(addr);
}
static __inline void __raw_writesl(unsigned long addr, const void *data,
								   int longlen)
{
	uint32_t *buf = (uint32_t *)data;
	while (longlen--)
		__arch_putl(*buf++, addr);
}
static __inline void __raw_writesb(unsigned long addr, const void *data,
								   int bytelen)
{
	uint8_t *buf = (uint8_t *)data;
	while (bytelen--)
		__arch_putb(*buf++, addr);
}
#define readsl(a, d, s)				 __raw_readsl((unsigned long)a, d, s)
#define readsb(a, d, s)				 __raw_readsb((unsigned long)a, d, s)
#define writesl(a, d, s)			 __raw_writesl((unsigned long)a, d, s)
#define writesb(a, d, s)			 __raw_writesb((unsigned long)a, d, s)

#define CQSPI_IS_ADDR(cmd_len)		 (cmd_len > 1 ? 1 : 0)

#define CQSPI_NO_DECODER_MAX_CS		 4
#define CQSPI_DECODER_MAX_CS		 16
#define CQSPI_READ_CAPTURE_MAX_DELAY 16

struct qspi_platdata {
	u32 max_hz;
	void *regbase;
	void *ahbbase;

	u32 page_size;
	u32 block_size;
	u32 tshsl_ns;
	u32 tsd2d_ns;
	u32 tchsh_ns;
	u32 tslch_ns;
	u32 sram_size;
};

struct cadence_spi_priv {
	void *regbase;
	void *ahbbase;
	size_t cmd_len;
	u8 cmd_buf[32];
	size_t data_len;

	int qspi_is_init;
	unsigned int qspi_calibrated_hz;
	unsigned int qspi_calibrated_cs;
	unsigned int previous_hz;
};

/* Functions call declaration */
void qspi_apb_controller_init(struct qspi_platdata *plat);
void qspi_apb_controller_enable(void *reg_base_addr);
void qspi_apb_controller_disable(void *reg_base_addr);

int qspi_apb_command_read(void *reg_base_addr,
						  unsigned int cmdlen, const u8 *cmdbuf, unsigned int rxlen, u8 *rxbuf);
int qspi_apb_command_write(void *reg_base_addr,
						   unsigned int cmdlen, const u8 *cmdbuf,
						   unsigned int txlen, const u8 *txbuf);

int qspi_apb_indirect_read_setup(struct qspi_platdata *plat,
								 unsigned int cmdlen, unsigned int rx_width, const u8 *cmdbuf);
int qspi_apb_indirect_read_execute(struct qspi_platdata *plat,
								   unsigned int rxlen, u8 *rxbuf);
int qspi_apb_indirect_write_setup(struct qspi_platdata *plat,
								  unsigned int cmdlen, const u8 *cmdbuf);
int qspi_apb_indirect_write_execute(struct qspi_platdata *plat,
									unsigned int txlen, const u8 *txbuf);

void qspi_apb_chipselect(void *reg_base,
						 unsigned int chip_select, unsigned int decoder_enable);
void qspi_apb_set_clk_mode(void *reg_base, uint mode);
void qspi_apb_config_baudrate_div(void *reg_base,
								  unsigned int ref_clk_hz, unsigned int sclk_hz);
unsigned int qspi_apb_get_baudrate_div(void *reg_base,
									   unsigned int ref_clk_hz);
void qspi_apb_delay(void *reg_base,
					unsigned int ref_clk, unsigned int sclk_hz,
					unsigned int tshsl_ns, unsigned int tsd2d_ns,
					unsigned int tchsh_ns, unsigned int tslch_ns);
void qspi_apb_enter_xip(void *reg_base, char xip_dummy);
void qspi_apb_readdata_capture(void *reg_base,
							   unsigned int bypass, unsigned int delay);

#endif /* __CADENCE_QSPI_H__ */
