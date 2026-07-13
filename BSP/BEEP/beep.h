#ifndef __BEEP_H
#define __BEEP_H

#include "main.h"

// 蜂鸣器：低电平触发（输出低电平持续响，高电平停止）
// 硬件连接：I/O -> PA6

#define BEEP_GPIO_PORT GPIOA
#define BEEP_GPIO_PIN  GPIO_PIN_6

static inline void BEEP_On(void)
{
    HAL_GPIO_WritePin(BEEP_GPIO_PORT, BEEP_GPIO_PIN, GPIO_PIN_RESET);
}

static inline void BEEP_Off(void)
{
    HAL_GPIO_WritePin(BEEP_GPIO_PORT, BEEP_GPIO_PIN, GPIO_PIN_SET);
}

#endif

