#include <rtthread.h>
#ifdef RT_USING_ULOG
#include <ulog.h>
#endif

#include "app_turmass.h"
#include "app_mqtt.h"
#include "bwps_port.h"
#include "bwps_host_layer.h"

bwps_error_t bwps_host_exe_func(struct bwps_control_logic_data* data)
{
    app_mqtt_publish(data->mac,data->sequence,data->time_slot,data->len,data->buf);
    return BWPS_OK;
}

int app_turmass_init(void)
{
    bwps_user_init();
    bwps_host_start(bwps_host_exe_func);
    return 0;
}

