#ifndef H_APP_MQTT_
#define H_APP_MQTT_

#ifdef __cplusplus
extern "C" {
#endif

void app_mqtt_publish(uint32_t mac, uint16_t sequence, uint16_t time_slot, uint16_t len, uint8_t *buf);
int app_mqtt_init(void);

#ifdef __cplusplus
}
#endif

#endif /* H_APP_MQTT_ */
