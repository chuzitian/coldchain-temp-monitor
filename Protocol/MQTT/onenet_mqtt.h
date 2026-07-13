#ifndef __ONENET_MQTT_H
#define __ONENET_MQTT_H

#include "main.h"
#include "user_config.h"
#include "esp_8266.h"
#include "stdio.h"

//³õÊ¼»¯onenet mqttÐ­Òé（仅负责 MQTT 连接；WiFi 由上层先调用 esp_8266_init()）
void OneNET_MQTT_Init(void);

//Á¬½ÓOnenetÆ½Ì¨
void OneNET_MQTT_Connect(void);

//ÏòOnenetÆ½Ì¨·¢²¼Êý¾Ý：温度*10，例如 25.5 -> 255；-3.2 -> -32
void OneNET_MQTT_Publish_Temp_x10(int16_t temp_x10);
void OneNET_MQTT_Publish_Temp2_x10(int16_t temp_x10);
void OneNET_MQTT_Publish_Temps_x10(int16_t temp1_x10, int16_t temp2_x10);

// 订阅控制指令主题
void OneNET_MQTT_Subscribe(void);

// 拼接上传参数的 JSON 字符串（需要转义后再作为 AT+MQTTPUB 的 payload）
void OneNET_JSON_Params_Temp_x10(char *buf, int16_t temp_x10);
void OneNET_JSON_Params_Temp2_x10(char *buf, int16_t temp_x10);
void OneNET_JSON_Params_Temps_x10(char *buf, int16_t temp1_x10, int16_t temp2_x10);

#endif

