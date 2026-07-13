#pragma once

// =========================
// 用户可修改的配置项
// =========================

// WiFi 参数（ESP8266 Station）
#define WIFI_SSID           "YOUR_SSID"
#define WIFI_PASS           "YOUR_PASSWORD"

// 上位机 TCP Server 参数（ESP8266 作为 TCP Client）
#define TCP_SERVER_IP       "192.168.1.100"
#define TCP_SERVER_PORT     9000

// 采样与上报周期（毫秒）
#define TEMP_SAMPLE_PERIOD_MS    1000
#define TEMP_UPLOAD_PERIOD_MS    1000

// DS18B20 GPIO（与你的文档一致：DQ -> PA7）
// 这些宏在 ds18b20.c 里会用到
#define DS18B20_GPIO_PORT   GPIOA
#define DS18B20_GPIO_PIN    GPIO_PIN_7

// 蜂鸣器 GPIO（与你的文档一致：I/O -> PA6，低电平触发）
#define BUZZER_GPIO_PORT    GPIOA
#define BUZZER_GPIO_PIN     GPIO_PIN_6

// USART2 连接 ESP8266 的 AT 波特率（CubeMX 中也要一致）
#define ESP_UART_BAUD       115200

// ESP8266 AT 命令超时（毫秒）
#define ESP_AT_TIMEOUT_MS   3000

// 重连间隔（毫秒）
#define ESP_RECONNECT_INTERVAL_MS  3000

