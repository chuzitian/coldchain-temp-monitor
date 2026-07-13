#ifndef __USER_CONFIG_H
#define __USER_CONFIG_H

// WIFI配置
#define DEMO_WIFI_SSID          "RedmiK50"
#define DEMO_WIFI_PWD           "Z@z123456"

/* 本地 TCP 上位机（未使用，与 OneNET MQTT 无关）
#define DEMO_TCP_SERVER_IP      "192.168.2.53"
#define DEMO_TCP_SERVER_PORT    "8080"
*/

// ONENET MQTT 配置（与 AT+MQTTUSERCFG 对应：clientId / username(产品ID) / password(Token)）
#define ONENET_PROID         "HTSU3K2Uw4"
#define ONENET_DEVICE_NAME   "Demo1"
#define ONENET_ACCESS_KEY    "version=2018-10-31&res=products%2FHTSU3K2Uw4%2Fdevices%2FDemo1&et=1900633472&method=md5&sign=wtdL07pIglW5doMLCpiIIA%3D%3D"
// OneNET MQTT 服务器
#define MQTT_TCP_SERVER     "mqtts.heclouds.com"
// OneNET mqtt服务器端口
#define MQTT_TCP_PORT       1883
// OneNET mqtt心跳测试配置
#define MQTT_KEEP_ALIVE     60

#endif
