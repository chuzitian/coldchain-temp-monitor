#include "esp8266_at.h"
#include "app_config.h"

#include <string.h>
#include <stdio.h>
#include <stdarg.h>

// ============ 简易行缓冲（AT 回包按 \r\n 分行） ============
static char s_lineBuf[256];
static uint16_t s_lineLen = 0;

static volatile EspAppCmd s_appCmd = ESP_APP_CMD_NONE;

EspAppCmd ESP_PopAppCmd(void)
{
    EspAppCmd c = s_appCmd;
    s_appCmd = ESP_APP_CMD_NONE;
    return c;
}

static void uart_tx(UART_HandleTypeDef *huart, const char *s)
{
    if (!huart || !s) return;
    HAL_UART_Transmit(huart, (uint8_t*)s, (uint16_t)strlen(s), ESP_AT_TIMEOUT_MS);
}

static void uart_tx_fmt(UART_HandleTypeDef *huart, const char *fmt, ...)
{
    char buf[256];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    uart_tx(huart, buf);
}

static void esp_send_cmd(Esp8266 *esp, const char *cmd)
{
    uart_tx(esp->huart, cmd);
    uart_tx(esp->huart, "\r\n");
}

void ESP_Init(Esp8266 *esp, UART_HandleTypeDef *huart)
{
    if (!esp) return;
    memset(esp, 0, sizeof(*esp));
    esp->huart = huart;
    esp->state = ESP_STATE_INIT;
    esp->wifiConnected = false;
    esp->tcpConnected = false;
}

// 解析 AT 回包行（不含 \r\n）
void ESP_OnLine(Esp8266 *esp, const char *line)
{
    if (!esp || !line) return;

    // WiFi/TCP 状态识别（不同固件回包会有差异，尽量做宽松匹配）
    if (strstr(line, "WIFI CONNECTED")) esp->wifiConnected = true;
    if (strstr(line, "WIFI GOT IP"))    esp->wifiConnected = true;
    if (strstr(line, "WIFI DISCONNECT")) esp->wifiConnected = false;

    if (strstr(line, "CONNECT")) {
        // 某些固件会回 "CONNECT" / "0,CONNECT"
        // 这里不直接置 tcpConnected，等到 CIPSTART OK 更稳；但先乐观置位也可以
    }
    if (strstr(line, "CLOSED")) {
        esp->tcpConnected = false;
    }

    // 应用层指令：上位机透传过来的一行文本
    if (strcmp(line, "ALARM_ON") == 0) {
        s_appCmd = ESP_APP_CMD_ALARM_ON;
    } else if (strcmp(line, "ALARM_OFF") == 0) {
        s_appCmd = ESP_APP_CMD_ALARM_OFF;
    }
}

// UART 收到的字节流喂入，自动按 \n 分行
void ESP_OnUartByte(Esp8266 *esp, uint8_t b)
{
    (void)esp;
    if (b == '\r') return;
    if (b == '\n') {
        if (s_lineLen > 0 && s_lineLen < (sizeof(s_lineBuf) - 1)) {
            // 用 '\0' 标记“完整一行”结束，供主循环 pop_line() 取走
            s_lineBuf[s_lineLen++] = '\0';
        } else {
            // 空行或溢出：丢弃
            s_lineLen = 0;
        }
        return;
    }

    if (s_lineLen < (sizeof(s_lineBuf) - 1)) {
        s_lineBuf[s_lineLen++] = (char)b;
    } else {
        // overflow: drop
        s_lineLen = 0;
    }
}

// 从行缓冲中取出一行（线程不安全；建议在主循环里关中断或用临界区）
static bool pop_line(char *out, uint16_t outSize)
{
    if (s_lineLen == 0) return false;

    // 找到 '\0' 之前的内容：但我们只在收到 \n 时置 '\0'。
    // 为了简化：当收到 \n 时只置 '\0' 不清空长度，这里检测是否包含 '\0'
    uint16_t n = 0;
    while (n < s_lineLen && s_lineBuf[n] != '\0') n++;
    if (n == s_lineLen) return false; // 还没形成完整行

    if (out && outSize > 0) {
        uint16_t copy = (n < (outSize - 1)) ? n : (outSize - 1);
        memcpy(out, s_lineBuf, copy);
        out[copy] = '\0';
    }

    // 将剩余数据前移（包括 \0 后面的可能字节）
    uint16_t remain = s_lineLen - (n + 1);
    if (remain > 0) {
        memmove(s_lineBuf, &s_lineBuf[n + 1], remain);
    }
    s_lineLen = remain;
    return true;
}

static uint32_t s_lastAttemptMs = 0;

void ESP_Task(Esp8266 *esp, uint32_t nowMs)
{
    if (!esp || !esp->huart) return;

    // 先把 UART 收到的行取出来解析
    char line[256];
    // 简化：这里不做中断临界区，实际项目可用 __disable_irq/__enable_irq 包住 pop_line
    while (pop_line(line, sizeof(line))) {
        ESP_OnLine(esp, line);
    }

    // 状态机：每隔一段时间尝试推进一次
    if ((nowMs - s_lastAttemptMs) < ESP_RECONNECT_INTERVAL_MS) return;
    s_lastAttemptMs = nowMs;

    switch (esp->state) {
    case ESP_STATE_INIT:
        // 基础初始化：关闭回显、设 Station、允许多连接=0
        esp_send_cmd(esp, "AT");
        esp_send_cmd(esp, "ATE0");
        esp_send_cmd(esp, "AT+CWMODE=1");
        esp_send_cmd(esp, "AT+CIPMUX=0");
        esp->state = ESP_STATE_WIFI_CONNECTING;
        break;

    case ESP_STATE_WIFI_CONNECTING:
        if (!esp->wifiConnected) {
            uart_tx_fmt(esp->huart, "AT+CWJAP=\"%s\",\"%s\"\r\n", WIFI_SSID, WIFI_PASS);
        } else {
            esp->state = ESP_STATE_TCP_CONNECTING;
        }
        break;

    case ESP_STATE_TCP_CONNECTING:
        if (!esp->wifiConnected) {
            esp->tcpConnected = false;
            esp->state = ESP_STATE_WIFI_CONNECTING;
            break;
        }
        if (!esp->tcpConnected) {
            uart_tx_fmt(esp->huart, "AT+CIPSTART=\"TCP\",\"%s\",%d\r\n", TCP_SERVER_IP, TCP_SERVER_PORT);
            // 这里不等待 OK，靠后续回包来判断；若固件不回明确标志，可改成收到 "OK"/"ALREADY CONNECTED" 就置位
            // 为了尽快进入 READY，这里乐观置位，失败则 CLOSED 会打回 false
            esp->tcpConnected = true;
        } else {
            esp->state = ESP_STATE_READY;
        }
        break;

    case ESP_STATE_READY:
        if (!esp->wifiConnected) {
            esp->tcpConnected = false;
            esp->state = ESP_STATE_WIFI_CONNECTING;
        } else if (!esp->tcpConnected) {
            esp->state = ESP_STATE_TCP_CONNECTING;
        }
        break;
    }
}

bool ESP_SendTcpText(Esp8266 *esp, const char *text)
{
    if (!esp || !esp->huart || !text) return false;
    if (esp->state != ESP_STATE_READY || !esp->tcpConnected) return false;

    uint16_t len = (uint16_t)strlen(text);
    uart_tx_fmt(esp->huart, "AT+CIPSEND=%u\r\n", (unsigned)len);
    // 某些固件需要等待 '>' 提示，这里简化处理，直接发；若不稳定可改成收到 '>' 再发
    HAL_Delay(20);
    HAL_UART_Transmit(esp->huart, (uint8_t*)text, len, ESP_AT_TIMEOUT_MS);
    return true;
}

