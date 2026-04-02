#ifndef H_APP_LOCALDATA_
#define H_APP_LOCALDATA_

#ifdef __cplusplus
extern "C" {
#endif

int app_localdata_init(void);

void app_localdata_get_mqtt_client_id(char *mqtt_client_id, uint32_t len);

#ifdef __cplusplus
}
#endif

#endif /* H_APP_LOCALDATA_ */
