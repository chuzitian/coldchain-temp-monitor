#include "onenet_mqtt.h"

// MQTT 连接状态标记
static uint8_t s_mqtt_connected = 0U;

// 检查连接并在断开时重连
static void OneNET_CheckConnection(void)
{
    // 如果没有连接标记，尝试连一次
    if (!s_mqtt_connected) {
        printf("[MQTT] Not connected, trying to connect...\r\n");
        OneNET_MQTT_Connect();
    }
}

static uint8_t wait_resp_contains(const char *ack, uint32_t timeout_ms)
{
    while (timeout_ms > 0U)
    {
        uint8_t *ret = esp_8266_uart_rx_get_frame();
        if (ret != NULL)
        {
            if ((ack != NULL) && (strstr((const char *)ret, ack) != NULL))
            {
                return ESP_8266_EOK;
            }
            if ((strstr((const char *)ret, "ERROR") != NULL) ||
                (strstr((const char *)ret, "CME ERROR") != NULL))
            {
                return ESP_8266_ERROR;
            }
            esp_8266_uart_rx_buf_reset();
        }
        HAL_Delay(1);
        timeout_ms--;
    }
    return ESP_8266_ETIMEOUT;
}

// 温度×10 → JSON 数字字符串（一位小数），如 255 -> "25.5"
static void temp_x10_to_decstr(char *out, int16_t temp_x10)
{
    int16_t abs_x10 = (temp_x10 >= 0) ? temp_x10 : (int16_t)(-temp_x10);
    int16_t int_part = abs_x10 / 10;
    int16_t frac_part = abs_x10 % 10;

    if (temp_x10 < 0)
    {
        sprintf(out, "-%d.%d", int_part, frac_part);
    }
    else
    {
        sprintf(out, "%d.%d", int_part, frac_part);
    }
}

// 向 OneNET 平台发布属性上报（原始 JSON，走 MQTTPUBRAW）
static void OneNET_MQTT_Publish_PropertyRaw(const char *raw_json)
{
    OneNET_CheckConnection();
    if (!s_mqtt_connected)
    {
        printf("[MQTT] Skip publish: no connection\r\n");
        return;
    }

    uint16_t json_len = (uint16_t)strlen(raw_json);
    char mqtt_pubraw[192];
    // 使用 QoS 0 发送，减少等待时间，提高稳定性
    (void)snprintf(
        mqtt_pubraw,
        sizeof(mqtt_pubraw),
        "AT+MQTTPUBRAW=0,\"$sys/%s/%s/thing/property/post\",%u,0,0",
        ONENET_PROID,
        ONENET_DEVICE_NAME,
        (unsigned)json_len);

    for (uint8_t retry = 0; retry < 2U; retry++)
    {
        // 先发 MQTTPUBRAW 命令并等待 '>'
        uint8_t r = esp_8266_send_at_cmd(mqtt_pubraw, ">", 3000);
        if (r != ESP_8266_EOK)
        {
            printf("AT+MQTTPUBRAW cmd failed, code=%u\r\n", (unsigned)r);
            // 如果是因为连接断了导致的失败，清除连接标记
            if (r == ESP_8266_ERROR) s_mqtt_connected = 0;
            HAL_Delay(500);
            continue;
        }

        // 稍微停顿一下，确保模块准备好接收数据
        HAL_Delay(50);

        // 再发送原始 JSON payload
        HAL_UART_Transmit(&huart2, (uint8_t *)raw_json, json_len, 1000);

        // 等待 OK，超时时间稍微加长一点
        r = wait_resp_contains("OK", 3000);
        if (r == ESP_8266_EOK)
        {
            printf("[MQTT] Publish OK\r\n");
            return;
        }
        printf("[MQTT] Publish failed, retry...\r\n");
        HAL_Delay(200);
    }
}

// 初始化 OneNET MQTT 协议（仅做 MQTT 连接；WiFi 初始化由上层负责）
void OneNET_MQTT_Init(void)
{
    s_mqtt_connected = 0U;
    OneNET_MQTT_Connect();
}

// 连接 OneNET 平台
void OneNET_MQTT_Connect(void)
{
    HAL_Delay(500);

    // 清理可能残留的 MQTT 会话（忽略返回，防止状态机卡在旧连接）
    (void)esp_8266_send_at_cmd("AT+MQTTCLEAN=0", "OK", 1000);
    HAL_Delay(100);

    // 配置用户信息（clientId / username(产品ID) / password(Token)）
    char mqtt_cfg[512];
    (void)snprintf(
        mqtt_cfg,
        sizeof(mqtt_cfg),
        "AT+MQTTUSERCFG=0,1,\"%s\",\"%s\",\"%s\",0,0,\"\"",
        ONENET_DEVICE_NAME,
        ONENET_PROID,
        ONENET_ACCESS_KEY);

    // 长命令建议超时加大；固件不同可适当再调
    for (uint8_t retry = 0; retry < 3U; retry++)
    {
        uint8_t r = esp_8266_send_at_cmd(mqtt_cfg, "OK", 3000);
        if (r == ESP_8266_EOK)
        {
            printf("AT+MQTTUSERCFG success!\r\n");
            break;
        }
        HAL_Delay(500);
        printf("AT+MQTTUSERCFG retry %u...\r\n", (unsigned)retry + 1U);
    }

    // 当前固件不支持 MQTTLONGPASSWORD，直接使用完整 MQTTUSERCFG 更稳定

    // 连接平台（broker）：
    // 1) 先试配置中的 MQTT_TCP_SERVER
    // 2) 若失败，再试另一个常见 OneNET 域名（mqtt <-> mqtts）
    // 3) reconnect 设为 0，避免旧会话干扰导致的 CONNECT ERROR
    HAL_Delay(500);
    const char *hosts[2];
    hosts[0] = MQTT_TCP_SERVER;
    if (strcmp(MQTT_TCP_SERVER, "mqtt.heclouds.com") == 0)
    {
        hosts[1] = "mqtts.heclouds.com";
    }
    else if (strcmp(MQTT_TCP_SERVER, "mqtts.heclouds.com") == 0)
    {
        hosts[1] = "mqtt.heclouds.com";
    }
    else
    {
        hosts[1] = "mqtts.heclouds.com";
    }

    uint8_t conn_ok = 0U;
    for (uint8_t h = 0; h < 2U && !conn_ok; h++)
    {
        char mqtt_conn[192];
        (void)snprintf(
            mqtt_conn,
            sizeof(mqtt_conn),
            "AT+MQTTCONN=0,\"%s\",%d,0",
            hosts[h],
            MQTT_TCP_PORT);

        printf("try broker: %s:%d\r\n", hosts[h], MQTT_TCP_PORT);

        for (uint8_t retry = 0; retry < 3U; retry++)
        {
            // MQTTCONN 有时需要更久（重传/网络差/固件处理慢）
            uint8_t r = esp_8266_send_at_cmd(mqtt_conn, "OK", 20000);
            if (r == ESP_8266_EOK)
            {
                printf("AT+MQTTCONN success!\r\n");
                conn_ok = 1U;
                break;
            }
            {
                const char *resp = esp_8266_get_last_at_resp();
                printf("AT+MQTTCONN failed, code=%u, resp=%s\r\n",
                       (unsigned)r,
                       (resp != NULL && resp[0] != '\0') ? resp : "(empty)");
            }
            HAL_Delay(500);
            printf("AT+MQTTCONN retry %u...\r\n", (unsigned)retry + 1U);
        }
    }

    s_mqtt_connected = conn_ok;
    
    if (s_mqtt_connected) {
        OneNET_MQTT_Subscribe();
    }
}

// 订阅物模型属性设置主题
void OneNET_MQTT_Subscribe(void)
{
    if (!s_mqtt_connected) return;

    char mqtt_sub[192];
    // 订阅标准物模型设置主题：$sys/{pid}/{dev}/thing/property/set
    (void)snprintf(mqtt_sub, sizeof(mqtt_sub), "AT+MQTTSUB=0,\"$sys/%s/%s/thing/property/set\",0", ONENET_PROID, ONENET_DEVICE_NAME);
    
    for (uint8_t retry = 0; retry < 3U; retry++) {
        if (esp_8266_send_at_cmd(mqtt_sub, "OK", 3000) == ESP_8266_EOK) {
            printf("[MQTT] Topic Subscribed!\r\n");
            break;
        }
        HAL_Delay(500);
    }
}

// 向 OneNET 平台发布温度（只发布 Temp）
void OneNET_MQTT_Publish_Temp_x10(int16_t temp_x10)
{
    char buf[200];
    OneNET_JSON_Params_Temp_x10(buf, temp_x10);
    OneNET_MQTT_Publish_PropertyRaw(buf);
}

// 只发布第二路 Temp2
void OneNET_MQTT_Publish_Temp2_x10(int16_t temp_x10)
{
    char buf[200];
    OneNET_JSON_Params_Temp2_x10(buf, temp_x10);
    OneNET_MQTT_Publish_PropertyRaw(buf);
}

// 两路同一条 thing/property/post
void OneNET_MQTT_Publish_Temps_x10(int16_t temp1_x10, int16_t temp2_x10)
{
    char buf[256];
    // 与既有物模型字段保持一致（大小写敏感），避免平台“Publish OK 但属性不更新”
    OneNET_JSON_Params_Temps_x10(buf, temp1_x10, temp2_x10);
    OneNET_MQTT_Publish_PropertyRaw(buf);
}

// 拼接上传参数的 JSON 格式字符串（只包含 Temp）
void OneNET_JSON_Params_Temp_x10(char *buf, int16_t temp_x10)
{
    if (buf == NULL)
    {
        return;
    }

    char v[16];
    temp_x10_to_decstr(v, temp_x10);
    sprintf(
        buf,
        "{\"id\":\"123\",\"version\":\"1.0\",\"params\":{\"Temp\":{\"value\":%s}}}",
        v);
}

void OneNET_JSON_Params_Temp2_x10(char *buf, int16_t temp_x10)
{
    if (buf == NULL)
    {
        return;
    }

    char v[16];
    temp_x10_to_decstr(v, temp_x10);
    sprintf(
        buf,
        "{\"id\":\"123\",\"version\":\"1.0\",\"params\":{\"Temp2\":{\"value\":%s}}}",
        v);
}

void OneNET_JSON_Params_Temps_x10(char *buf, int16_t temp1_x10, int16_t temp2_x10)
{
    if (buf == NULL)
    {
        return;
    }

    char v1[16], v2[16];
    temp_x10_to_decstr(v1, temp1_x10);
    temp_x10_to_decstr(v2, temp2_x10);
    sprintf(
        buf,
        "{\"id\":\"123\",\"version\":\"1.0\",\"params\":{\"Temp\":{\"value\":%s},\"Temp2\":{\"value\":%s}}}",
        v1,
        v2);
}
