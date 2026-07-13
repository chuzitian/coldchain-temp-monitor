#ifndef __ESP_8266_H
#define __ESP_8266_H

#include "main.h"
//ÒýÈë´®¿Úµ×²ãÇý¶¯
#include "esp_8266_uart.h"
#include "user_config.h"

//¶¨ÒåESP8266 Ó²¼þÖØÖÃ ºê
#define ESP_8266_HW_RST(x)  do { x ? \
                                  HAL_GPIO_WritePin(GPIOA,GPIO_PIN_1,GPIO_PIN_SET): \
                                  HAL_GPIO_WritePin(GPIOA,GPIO_PIN_1,GPIO_PIN_RESET); \
                             }while(0)


// ESP8266 Ó²¼þ¸´Î»(hw_reset hardware)
//Ó²¼þ¸´Î»:Í¨¹ýRSTÒý½Å£¬À­¸ßÀ­µÍÊµÏÖÓ²¼þ¸´Î»
//Èí¼þ¸´Î»:Í¨¹ý·¢ËÍAT+RSTÖ¸ÁîÊµÏÖÈí¼þ¸´Î»
uint8_t esp_8266_hw_reset(void);

//³õÊ¼8266£¬ÄÜÁ¬ÉÏwifi
uint8_t esp_8266_init(void);

#endif


