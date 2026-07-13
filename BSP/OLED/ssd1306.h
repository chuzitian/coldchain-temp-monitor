#ifndef SSD1306_H
#define SSD1306_H

#include "main.h"
#include "stm32f1xx_hal_i2c.h"

/* 使用 CubeMX 里接 OLED 的 I2C：默认 I2C1(PB6/PB7)。若屏接在 I2C2，改为 &hi2c2 */
void OLED_Init(I2C_HandleTypeDef *hi2c);
void OLED_Clear(void);
void OLED_Refresh(void);

/* x: 列 0~127；page: 顶行所在页 0~6（8×16 字占 2 页，与 32-OLED ascii_1608 一致） */
void OLED_DrawString(uint8_t x, uint8_t page, const char *s);

/*
 * 两路各 2 行：id:1 / temp:xx.x；id:2 / temp:xx.x（PCtoLCD 的 id/temp/冒号，数字 ascii_1608）
 * temp_x10 为温度×10，如 255=25.5℃
 */
void OLED_ShowTemps(int16_t t1_x10, int16_t t2_x10, uint8_t ok1, uint8_t ok2);

#endif
