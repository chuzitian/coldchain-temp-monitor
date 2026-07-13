#ifndef __ESP_8266_UART_H
#define __ESP_8266_UART_H

#include "main.h"
#include "stdarg.h"
#include "string.h"
#include "stdio.h"

// MQTTUSERCFG/Token 很长，缓冲区必须足够大，避免截断/溢出
#define ESP_8266_UART_RX_BUF_SIZE 512
#define ESP_8266_UART_TX_BUF_SIZE 512

//¶¨Òå´íÎó±àÂë:
//Ã»ÓÐ´íÎó
#define ESP_8266_EOK 0
//Í¨ÓÃ´íÎó
#define ESP_8266_ERROR 1
//³¬Ê±´íÎó
#define ESP_8266_ETIMEOUT 2
//²ÎÊý´íÎó
#define ESP_8266_EINVAL 3

//ÒýÓÃuart2´®¿Ú¾ä±ú
extern UART_HandleTypeDef huart2;

//Æ´½ÓÖ¸Áî×Ö·û´®£¬Ê¹ÓÃusart2·¢ËÍ¸ø8266
void esp_8266_uart_printf(char * fmt,...);

//·¢ËÍATÖ¸Áî
//cmd: Òª·¢ËÍ¸ø8266µÄÖ¸Áî
//ack: ÆÚÍûµÃµ½µÄ8266µÄÏìÓ¦ÄÚÈÝ
//timeout: µÈ´ýÏìÓ¦ÊÇµÄ³¬Ê±Ê±¼ä
uint8_t esp_8266_send_at_cmd(char * cmd,char * ack,uint32_t timeout);

// ÖØÖÃuart½ÓÊÕ»º³å
void esp_8266_uart_rx_buf_reset(void);

//´Ó½ÓÊÕ»º³åÇøÖÐ£¬»ñÈ¡½ÓÊÕµ½µÄÏìÓ¦ÄÚÈÝ
uint8_t * esp_8266_uart_rx_get_frame(void);

//´®¿Ú³õÊ¼»¯
void esp_8266_uart_init(void);

// 获取最近一次 AT 命令接收到的原始响应（用于调试）
const char * esp_8266_get_last_at_resp(void);

#endif


