#ifndef H_APP_TURMASS_
#define H_APP_TURMASS_

#ifdef __cplusplus
extern "C" {
#endif

#define HARD_TIMESLOT_NUMBERS 20
#define TIMESLOT_ROUNDS 10

struct app_turmass_data_t
{
    uint32_t head;
    uint32_t mac;
    uint16_t time_slot;
    int16_t rssi;
    uint16_t sequence;
    uint16_t len;
    uint32_t crc;
    uint8_t buf[580];
};

typedef struct bwps_beacon_general_data
{
    uint32_t type;
    uint32_t mac;
    uint8_t reserve_1[72];
    uint8_t buf[500];
} bwps_beacon_general_data_t;

typedef struct bwps_beacon_sequence_data
{
    uint8_t reserve_1[72];
    uint16_t sequence_buf[200];
    uint16_t reserve_2[50];
} bwps_beacon_sequence_data_t;

typedef struct bwps_beacon_raw_data
{
    uint8_t buf[572];
} bwps_beacon_raw_data_t;

typedef struct bwps_beacon_mac_data
{
    uint8_t reserve_1[72];
    uint32_t mac_buf[100];
    uint32_t reserve_2[25];
} bwps_beacon_mac_data_t;

union bwps_beacon_data_union
{
    bwps_beacon_sequence_data_t sequence_data;
    bwps_beacon_mac_data_t mac_data;
    bwps_beacon_raw_data_t raw_data;
};

typedef struct bwps_beacon_data
{
    uint32_t type;
    uint32_t mac;
    union bwps_beacon_data_union union_data;
} bwps_beacon_data_t;

void app_release_sequence_semaphore(void);
void tkm_101_write_queue(const char * data, int len);
int tkm_101_get_receive_queue(char* buf);
int app_get_turmass_data(struct app_turmass_data_t *data);
void app_release_turmass_round_number(void);
int app_turmass_init(void);

#ifdef __cplusplus
}
#endif

#endif /* H_APP_TURMASS_ */
