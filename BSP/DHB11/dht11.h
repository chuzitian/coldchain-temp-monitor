#ifndef _dht11_H
#define _dht11_H

#include "main.h"
#include "delay.h"

//类型别名
#define u8 uint8_t

#define DHT11 			GPIO_PIN_11
#define GPIO_DHT11 		GPIOA

//读取数据引脚的电平
#define DHT11_DQ_IN() 	HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_11)	//输入
//设置数据引脚的电平
#define DHT11_DQ_OUT(n) HAL_GPIO_WritePin(GPIOA,GPIO_PIN_11,(GPIO_PinState)n) //设置引脚高低电平 	                                //输出

void DHT11_IO_OUT(void);
void DHT11_IO_IN(void);
u8 DHT11_Init(void);
void DHT11_Rst(void);
u8 DHT11_Check(void);
u8 DHT11_Read_Bit(void);
u8 DHT11_Read_Byte(void);
u8 DHT11_Read_Data(u8 *temp,u8 *humi);


#endif
