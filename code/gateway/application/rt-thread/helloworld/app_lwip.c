#include <rtthread.h>
#ifdef RT_USING_ULOG
#include <ulog.h>
#endif

#include "app_lwip.h"

extern int lwip_main_loop_init(void);

int app_lwip_init(void)
{
    lwip_main_loop_init();
    return 0;
}
INIT_DEVICE_EXPORT(app_lwip_init);
