#include <stdint.h>

#define STACK_INIT_VALUE (0x51525251)

#define STACK_CHK_EN	 (1)

extern uint32_t _heap_end;
extern uint32_t _sp;

void tk_stack_drv_chk_init(void);
void tk_stack_drv_chk_usage(void);
