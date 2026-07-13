#include "delay.h"

//定时器
extern TIM_HandleTypeDef htim4;

// 核心：微秒延时函数
void Delay_us(uint16_t us)
{
    //设置计时器初始计数值
    __HAL_TIM_SET_COUNTER(&htim4, 0);
    //启动计时器
    HAL_TIM_Base_Start(&htim4);
    //循环等待
    while (__HAL_TIM_GET_COUNTER(&htim4) < us);
    HAL_TIM_Base_Stop(&htim4);
}

// 毫秒延时（复用微秒延时，无需改）
void Delay_ms(uint16_t ms)
{
    for (uint32_t i = 0; i < ms; i++)
    {
        Delay_us(1000);
    }
}
