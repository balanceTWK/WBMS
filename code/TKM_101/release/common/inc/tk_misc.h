#ifndef __TK_MISC__
#define __TK_MISC__

#include "timer_hal.h"

void     tmr_meas_start(TIMER_TypeDef *TIMERx);
uint32_t tmr_meas_end(TIMER_TypeDef *TIMERx);
int      tiny_snprintf(char *buf, int size, const char *fmt, ...);

#endif /* __TK_MISC__ */
