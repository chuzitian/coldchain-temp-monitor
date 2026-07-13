#pragma once

#include "stm32f1xx_hal.h"
#include <stdbool.h>
#include <stdint.h>

typedef enum {
    ESP_STATE_INIT = 0,
    ESP_STATE_WIFI_CONNECTING,
    ESP_STATE_TCP_CONNECTING,
    ESP_STATE_READY,
} EspState;

typedef struct {
    UART_HandleTypeDef *huart;
    EspState state;
    bool tcpConnected;
    bool wifiConnected;
} Esp8266;

// 初始化（传入 USART2 句柄）
void ESP_Init(Esp8266 *esp, UART_HandleTypeDef *huart);

// 在 main 循环中周期调用（处理重连与状态机）
void ESP_Task(Esp8266 *esp, uint32_t nowMs);

// 发送一行文本到 TCP（会自动 AT+CIPSEND）
// 返回 true 表示已发起发送（不代表服务器收到）
bool ESP_SendTcpText(Esp8266 *esp, const char *text);

// 将收到的一整行（以 \r\n 结尾）交给驱动解析
void ESP_OnLine(Esp8266 *esp, const char *line);

// 提供给串口接收中断：逐字节喂入（内部组包成行）
void ESP_OnUartByte(Esp8266 *esp, uint8_t b);

// 获取最近一次接收到的应用层指令（ALARM_ON / ALARM_OFF）
typedef enum {
    ESP_APP_CMD_NONE = 0,
    ESP_APP_CMD_ALARM_ON,
    ESP_APP_CMD_ALARM_OFF,
} EspAppCmd;

EspAppCmd ESP_PopAppCmd(void);

