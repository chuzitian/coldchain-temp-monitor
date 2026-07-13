#pragma once

#include "stm32f1xx_hal.h"

// 初始化 DS18B20（配置 GPIO 初始状态）
void DS18B20_Init(void);

// 读取温度（单位：0.1°C），返回 HAL_OK/ERROR
// 例如返回 255 表示 25.5°C；-35 表示 -3.5°C
HAL_StatusTypeDef DS18B20_ReadTemp_x10(int16_t *outTemp_x10);

