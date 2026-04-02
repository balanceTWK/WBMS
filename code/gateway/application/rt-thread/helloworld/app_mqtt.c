#include <rtthread.h>

// #if 0
// #define LOG_D(...) rt_kprintf(__VA_ARGS__)
// #else
// #define LOG_D(...)
// #endif

#define DBG_TAG "app_mqtt"
#define DBG_LVL DBG_INFO
#include <rtdbg.h>

#include "lwip/apps/mqtt.h"
#include "app_mqtt.h"
#include "bwps_port.h"

#include <string.h>
#include "jsmn.h"
#include "jsmn_util.h"

#include "bwps.h"

extern uint32_t global_boot_times;

#define LWIP_MQTT_EXAMPLE_IPADDR_INIT = IPADDR4_INIT(IPADDR_LOOPBACK)
#define MQTT_RESPONSE_OK_TOPIC "[{\"type\":\"report\",\"id\":\"%s\",\"boot_times\":%ld,\"Login time\":\"%.*s\"}]"
#define MQTT_RESPONSE_TERMINALS_TOPIC "[{\"type\":\"TERMINAL\",\"id\":\"%s\",\"time_slot\":\"%d\",\"mac\":\"0x%08X\"}]"
#define MQTT_TERMINALS_DATA_TOPIC "[{\"mac\":\"0x%08X\",\"sequence\":\"%d\",\"time_slot\":\"%d\",\"len\":\"%d\",\"date\":\"%s\",\"buf\":\"%s\"}]"

static ip_addr_t mqtt_ip LWIP_MQTT_EXAMPLE_IPADDR_INIT;
static mqtt_client_t *mqtt_client;
static rt_mq_t mqtt_from_server_mq;
static time_t login_time = (time_t)0;

static struct mqtt_connect_client_info_t mqtt_client_info =
    {
        WBMS_BOARD_ID,
        "wBMS_001", /* user */
        "wBMS_001", /* pass */
        60,         /* keep alive */
        NULL,       /* will_topic */
        NULL,       /* will_msg */
        0,          /* will_qos */
        0           /* will_retain */
#if LWIP_ALTCP && LWIP_ALTCP_TLS
        ,
        NULL
#endif
};

enum MQTT_TYPE_EUME
{
    MQTT_TYPE_TOPIC = 1,
    MQTT_TYPE_CONNECT_ERR,
    MQTT_TYPE_RAW
};

struct app_mqtt_data
{
    uint32_t type;
    uint32_t len;
    uint8_t data[MQTT_VAR_HEADER_BUFFER_LEN];
};

int StringToBuff(const char *str, uint32_t str_len, unsigned char *buf, uint32_t buf_len)
{
    char *p = NULL;
    char High = 0;
    char Low = 0;
    int Len = 0;
    int count = 0;
    p = (char *)str;
    Len = str_len;

    while (count < (Len / 2))
    {
        High = ((*p > '9') && ((*p <= 'F') || (*p <= 'f'))) ? *p - 0x30 - 7 : *p - 0x30;
        Low = (*(++p) > '9' && ((*p <= 'F') || (*p <= 'f'))) ? *p - 0x30 - 7 : *p - 0x30;
        buf[count] = ((High & 0x0f) << 4 | (Low & 0x0f));
        p++;
        count++;
        if (count >= buf_len)
        {
            break;
        }
    }

    return Len / 2 + Len % 2;
}

char *hexArrayToString(const unsigned char *hexArray, size_t arraySize)
{
    static char str[1161]; // 字符数组，长度为最大hex字节数 580 * 2 + 1（字符串结束符）
    // 检查输入数组是否有效
    if (hexArray == NULL || arraySize == 0)
    {
        return NULL;
    }

    // 计算字符串长度（每个字节转换为两个字符，再加上字符串结束符 '\0'）
    size_t stringLength = arraySize * 2;

    // 遍历十六进制数组，逐个转换为字符串
    for (size_t i = 0, j = 0; i < arraySize; ++i)
    {
        // 高位
        str[j++] = (hexArray[i] >> 4) < 10 ? (hexArray[i] >> 4) + '0' : (hexArray[i] >> 4) - 10 + 'A';
        // 低位
        str[j++] = (hexArray[i] & 0x0F) < 10 ? (hexArray[i] & 0x0F) + '0' : (hexArray[i] & 0x0F) - 10 + 'A';
    }

    // 添加字符串结束符
    str[stringLength] = '\0';

    return str;
}

static void mqtt_incoming_publish_cb(void *arg, const char *topic, u32_t tot_len)
{
    LOG_D("%s:%d topic:%s tot_len:%d\r\n", __FUNCTION__, __LINE__, topic, tot_len);
    struct app_mqtt_data buff;
    buff.type = MQTT_TYPE_TOPIC;
    buff.len = tot_len;
    rt_strncpy((char *)buff.data, topic, MQTT_VAR_HEADER_BUFFER_LEN - 1);
    rt_mq_send_wait(mqtt_from_server_mq, &buff, sizeof(buff), rt_tick_from_millisecond(500));
}

static void mqtt_incoming_data_cb(void *arg, const u8_t *data, u16_t len, u8_t flags)
{
    LOG_D("%s:%d len:%d", __FUNCTION__, __LINE__, len);
    struct app_mqtt_data buff;
    if (len <= MQTT_VAR_HEADER_BUFFER_LEN)
    {
        buff.type = MQTT_TYPE_RAW;
        buff.len = len;
        rt_memcpy(&(buff.data[0]), data, len);
        rt_mq_send_wait(mqtt_from_server_mq, &buff, sizeof(buff), rt_tick_from_millisecond(500));
    }
}

static void mqtt_connection_cb(mqtt_client_t *client, void *arg, mqtt_connection_status_t status)
{
    LOG_D("%s:%d", __FUNCTION__, __LINE__);
    struct app_mqtt_data data;
    if (status != MQTT_CONNECT_ACCEPTED)
    {
        LOG_E("%s:%d status:%d", __FUNCTION__, __LINE__, status);
        // mqtt_client_free(client);
        // mqtt_client = NULL;
        data.type = MQTT_TYPE_CONNECT_ERR;
        rt_mq_send_wait(mqtt_from_server_mq, &data, sizeof(data), rt_tick_from_millisecond(500));
    }
}

static void mqtt_request_cb(void *arg, err_t err)
{
    LOG_D("%s:%d", __FUNCTION__, __LINE__);
}

static void mqtt_publish_cb(void *arg, err_t err)
{
    LOG_D("%s:%d", __FUNCTION__, __LINE__);
}

void exe_mqtt_cmd(char *js, int len)
{
    static jsmntok_t tokens[100] = {0};
    static char pubmessage[512] = {0};
    jsmn_parser parser;
    jsmn_item_t root;
    int tokens_len;
    int root_array_size;
    jsmn_item_t root_ob_item;
    jsmn_item_t root_ob_type_item;
    jsmn_item_t root_ob_data_item;
    char *item_string;
    static char *Data_head = NULL;
    static uint8_t buf_temp[2048];
    uint32_t mac = 0;

    jsmn_init(&parser);
    memset(tokens, 0, sizeof(tokens));

    LOG_D("\r\n%s", js);

    tokens_len = jsmn_parse(&parser, js, len, tokens, sizeof(tokens) / sizeof(tokens[0]));

    if (tokens_len <= 0)
    {
        LOG_W("%s:%d tokens_len:%d", __FUNCTION__, __LINE__, tokens_len);
        return;
    }

    JSMN_ItemInit(&root, tokens, 0, tokens_len);
    root_array_size = JSMN_GetArraySize(&root);

    if (root_array_size < 0)
    {
        LOG_W("%s:%d root_array_size:%d", __FUNCTION__, __LINE__, root_array_size);
        return;
    }

    JSMN_GetArrayItem(&root, 0, &root_ob_item);

    if (JSMN_GetObjectItem(js, &root_ob_item, "type", &root_ob_type_item) != 0)
    {
        LOG_W("%s:%d", __FUNCTION__, __LINE__);
        return;
    }
    if (JSMN_GetObjectItem(js, &root_ob_item, "data", &root_ob_data_item) != 0)
    {
        LOG_W("%s:%d", __FUNCTION__, __LINE__);
        return;
    }

    item_string = JSMN_GetValueString(js, &root_ob_type_item);
    if (item_string == NULL)
    {
        LOG_W("%s:%d", __FUNCTION__, __LINE__);
        return;
    }

    LOG_D("\"%s\":%s", JSMN_GetString(js, &root_ob_type_item), item_string);
    if (strstr((char *)(item_string), "command") != NULL)
    {
        item_string = JSMN_GetValueString(js, &root_ob_data_item);
        if (item_string == NULL)
        {
            LOG_W("%s:%d", __FUNCTION__, __LINE__);
            return;
        }
        if (strstr((char *)(item_string), "AT+OK?") != NULL)
        {
            LOG_I("AT+OK");
            rt_snprintf(pubmessage, sizeof(pubmessage), MQTT_RESPONSE_OK_TOPIC, mqtt_client_info.client_id, global_boot_times, 25, ctime(&login_time));
            mqtt_publish(mqtt_client, "wBMS_001/report", pubmessage, rt_strnlen(pubmessage, sizeof(pubmessage)), 2, 0, mqtt_publish_cb, LWIP_CONST_CAST(void *, &mqtt_client_info));
        }
        else if (strstr((char *)(item_string), "AT+REBOOT") != NULL)
        {
            LOG_W("AT+REBOOT");
            rt_hw_cpu_reset();
        }
        else if (strstr((char *)(item_string), "AT+ADD_TERMINAL=") != NULL)
        {
            Data_head = strstr((char *)(item_string), "AT+ADD_TERMINAL=");
            Data_head += 18;
            mac = 0;
            memset(buf_temp, 0, sizeof(buf_temp));
            StringToBuff(Data_head, 8, (unsigned char *)buf_temp, sizeof(buf_temp));

            mac |= (uint32_t)(buf_temp[0] << 24);
            mac |= (uint32_t)(buf_temp[1] << 16);
            mac |= (uint32_t)(buf_temp[2] << 8);
            mac |= (uint32_t)(buf_temp[3] << 0);
            bwps_map_add_mac(mac);
            LOG_I("add terminal MAC: 0x%08X", mac);
        }
        else if (strstr((char *)(item_string), "AT+DEL_TERMINAL=") != NULL)
        {
            Data_head = strstr((char *)(item_string), "AT+DEL_TERMINAL=");
            Data_head += 18;
            mac = 0;
            memset(buf_temp, 0, sizeof(buf_temp));
            StringToBuff(Data_head, 8, (unsigned char *)buf_temp, sizeof(buf_temp));

            mac |= (uint32_t)(buf_temp[0] << 24);
            mac |= (uint32_t)(buf_temp[1] << 16);
            mac |= (uint32_t)(buf_temp[2] << 8);
            mac |= (uint32_t)(buf_temp[3] << 0);
            bwps_map_delete_mac(mac);
            LOG_I("delete terminal MAC: 0x%08X", mac);
        }
        else if (strstr((char *)(item_string), "AT+GET_TERMINALS") != NULL)
        {
            struct bwps_map_unit *map;
            map = bwps_get_map();
            for (int i = 0; i < BWPS_TERMINAL_NUMBERS; i++)
            {
                if (map[i].mac)
                {
                    rt_snprintf(pubmessage, sizeof(pubmessage), MQTT_RESPONSE_TERMINALS_TOPIC, mqtt_client_info.client_id, i,map[i].mac);
                    mqtt_publish(mqtt_client, "wBMS_001/report", pubmessage, rt_strnlen(pubmessage, sizeof(pubmessage)), 2, 0, mqtt_publish_cb, LWIP_CONST_CAST(void *, &mqtt_client_info));
                    rt_thread_mdelay(100);
                }
            }
        }
        else if (strstr((char *)(item_string), "AT+TERMINAL_SEND=") != NULL)
        {
            char *str;
            int temp_len;
            str = strstr((char *)(item_string), "AT+TERMINAL_SEND=");
            str+=19;
            mac = 0;
            memset(buf_temp, 0, sizeof(buf_temp));
            StringToBuff(str, 8, (unsigned char *)buf_temp, sizeof(buf_temp));

            mac |= (uint32_t)(buf_temp[0] << 24);
            mac |= (uint32_t)(buf_temp[1] << 16);
            mac |= (uint32_t)(buf_temp[2] << 8);
            mac |= (uint32_t)(buf_temp[3] << 0);
            LOG_I("mac:0x%08X",mac);
            str+=9;
            temp_len = StringToBuff(str, strlen(str), (unsigned char *)buf_temp, sizeof(buf_temp));
            bwps_put_raw_beacon_data(mac, buf_temp, temp_len);
        }
        else
        {
            LOG_W("unknown command:%s", item_string);
        }
    }
    else
    {
        LOG_W("unknown type:%s", item_string);
    }
}

void exe_mqtt_topic(const char *topic, u32_t tot_len)
{
    static struct app_mqtt_data data;
    static char buf[1024];
    int receive_len = 0;
    rt_err_t ret;
    if (strstr((char *)(topic), "wBMS_001/cmd") != NULL)
    {
        while (1)
        {
            ret = rt_mq_recv(mqtt_from_server_mq, &data, sizeof(data), rt_tick_from_millisecond(300));
            if (ret == RT_EOK)
            {
                rt_memcpy(&(buf[receive_len]), data.data, data.len);
                receive_len += data.len;
                if (receive_len >= tot_len)
                {
                    buf[receive_len] = 0;
                    break;
                }
            }
            else if (ret == RT_ETIMEOUT)
            {
                break;
            }
        }
        exe_mqtt_cmd(buf, tot_len);
    }
}

static void mqtt_thread(void *parameter)
{
    static struct app_mqtt_data buf;
    static char pubmessage[512] = {0};
    struct timeval tv = {0};
    struct timezone tz = {0};

    mqtt_from_server_mq = rt_mq_create("mqtt_from_server", sizeof(struct app_mqtt_data), 10 * 8, RT_IPC_FLAG_FIFO);
    while (1)
    {
        rt_thread_mdelay(5 * 1000);
        mqtt_ip.addr = ipaddr_addr(WBMS_MQTT_IP);
        mqtt_client = mqtt_client_new();

        mqtt_client_connect(mqtt_client,
                            &mqtt_ip, MQTT_PORT,
                            mqtt_connection_cb, LWIP_CONST_CAST(void *, &mqtt_client_info),
                            &mqtt_client_info);

        mqtt_set_inpub_callback(mqtt_client,
                                mqtt_incoming_publish_cb,
                                mqtt_incoming_data_cb,
                                LWIP_CONST_CAST(void *, &mqtt_client_info));

        mqtt_sub_unsub(mqtt_client,
                       "wBMS_001/cmd", 0,
                       mqtt_request_cb, LWIP_CONST_CAST(void *, &mqtt_client_info),
                       1);

        mqtt_sub_unsub(mqtt_client,
                       "wBMS_001/raw", 0,
                       mqtt_request_cb, LWIP_CONST_CAST(void *, &mqtt_client_info),
                       1);

        gettimeofday(&tv, &tz);
        login_time = tv.tv_sec;
        rt_snprintf(pubmessage, sizeof(pubmessage), MQTT_RESPONSE_OK_TOPIC, mqtt_client_info.client_id, global_boot_times, 25, ctime(&login_time));
        mqtt_publish(mqtt_client, "wBMS_001/login", pubmessage, rt_strnlen(pubmessage, sizeof(pubmessage)), 2, 0, mqtt_publish_cb, LWIP_CONST_CAST(void *, &mqtt_client_info));

        while (1)
        {
            rt_mq_recv(mqtt_from_server_mq, &buf, sizeof(buf), RT_WAITING_FOREVER);

            LOG_D("type:%d len:%d", buf.type, buf.len);
            if (buf.type == MQTT_TYPE_TOPIC)
            {
                exe_mqtt_topic((const char *)(buf.data), buf.len);
            }
            else if (buf.type == MQTT_TYPE_CONNECT_ERR)
            {
                break;
            }
        }
        mqtt_client_free(mqtt_client);
        mqtt_client = NULL;
        LOG_W("mqtt will reconnect!");
    }
}

void app_mqtt_publish(uint32_t mac, uint16_t sequence, uint16_t time_slot, uint16_t len, uint8_t *buf)
{
    static char pubmessage[2048] = {0};
    time_t now_time = (time_t)0;
    struct timeval tv = {0};
    struct timezone tz = {0};
    gettimeofday(&tv, &tz);
    now_time = tv.tv_sec;
    rt_snprintf(pubmessage, sizeof(pubmessage), MQTT_TERMINALS_DATA_TOPIC, mac, sequence, time_slot, len, ctime(&now_time), hexArrayToString(buf,len));
    mqtt_publish(mqtt_client, "wBMS_001/data", pubmessage, rt_strnlen(pubmessage, sizeof(pubmessage)), 2, 0, mqtt_publish_cb, LWIP_CONST_CAST(void *, &mqtt_client_info));
}

int app_mqtt_init(void)
{
    rt_thread_t tid = RT_NULL;
    /* 创建线程 1 */
    tid = rt_thread_create("app_mqtt",
                           mqtt_thread, (void *)1,
                           1024,
                           15, 10);
    if (tid != RT_NULL)
        rt_thread_startup(tid);

    return 0;
}
