#ifndef __DS18B20_H
#define __DS18B20_H

#include "main.h"
#include "delay.h"

// 方式 A：每只传感器一条独立线（不同 GPIO）
// 每条 DS18B20 数据线都需要外接 4.7k 上拉到 3.3V

typedef struct
{
    GPIO_TypeDef *port;
    uint16_t pin;
} DS18B20_Bus;

// 初始化（做一次 reset/presence 探测）
// 返回 0=成功(存在)、1=失败(未检测到)
uint8_t DS18B20_InitBus(const DS18B20_Bus *bus);

// 读取温度，返回温度 * 10（例如 25.5℃ -> 255；-3.2℃ -> -32）
// 返回 0 表示成功；非 0 表示失败（例如未回应）
uint8_t DS18B20_ReadTemp_x10_Bus(const DS18B20_Bus *bus, int16_t *out_temp_x10);

#endif

