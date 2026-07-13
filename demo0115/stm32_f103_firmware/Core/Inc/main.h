#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f1xx_hal.h"

// CubeMX 生成工程通常会声明这些句柄为 extern
extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;
extern TIM_HandleTypeDef htim4;

void Error_Handler(void);

#ifdef __cplusplus
}
#endif

