# STM32 远程温度监测系统（STM32 + ESP8266 + DS18B20 + MQTT）

> GitHub 风格项目说明文档，适用于本仓库根目录。

## 目录

- [项目简介](#项目简介)
- [功能亮点](#功能亮点)
- [系统架构](#系统架构)
- [硬件平台](#硬件平台)
- [主要模块](#主要模块)
- [配置说明](#配置说明)
- [运行与使用](#运行与使用)
- [控制指令](#控制指令)
- [注意事项](#注意事项)
- [推荐扩展](#推荐扩展)

## 项目简介

此项目实现了一个基于 STM32F103C8T6 的智能温度远程监测系统。STM32 负责双路 DS18B20 温度采集、OLED 显示和蜂鸣器报警；ESP8266 负责 WiFi 连接与 OneNET MQTT 数据上报。上位机使用 Qt 程序进行实时监控、历史查询和报警控制。

## 功能亮点

- 双路 DS18B20 温度采集，1 秒更新一次
- OLED 本地显示温度与传感器状态
- ESP8266 连接 WiFi，并通过 OneNET MQTT 上报数据
- 兼容 `ALARM_ON` / `ALARM_OFF` 与 `BeepSwitch` 控制命令
- 支持上位机远程蜂鸣器报警控制

## 系统架构

- 感知层：STM32F103C8T6 + DS18B20 ×2 + OLED + 蜂鸣器
- 传输层：ESP8266 WiFi 模块，通过 UART 与 STM32 交互
- 云端/应用层：OneNET MQTT 平台 + Qt 上位机（`demo0115`）

数据流：
- DS18B20 → STM32 → ESP8266 → OneNET MQTT → Qt 上位机

控制流：
- Qt 上位机 → OneNET MQTT → ESP8266 → STM32 → 蜂鸣器

## 硬件平台

- MCU：STM32F103C8T6
- 温度传感器：DS18B20 ×2
- 无线模块：ESP8266
- 显示屏：SSD1306 OLED
- 报警输出：蜂鸣器

## 主要模块

- `Core/Inc/user_config.h`
  - WiFi 和 OneNET 参数配置
- `Core/Src/main.c`
  - 主程序逻辑：温度采集、OLED 显示、ESP8266 初始化、MQTT 上报、命令处理
- `BSP/DS18B20/ds18b20.c` / `.h`
  - DS18B20 单总线驱动
- `BSP/BEEP/beep.h`
  - 蜂鸣器控制接口
- `BSP/WIFI/esp_8266.c` / `.h`
  - ESP8266 AT 命令与串口通信
- `Protocol/MQTT/onenet_mqtt.c` / `.h`
  - OneNET MQTT 连接、订阅与上报
- `BSP/OLED/ssd1306.c` / `.h`
  - OLED 显示驱动
- `demo0115/`
  - Qt 上位机程序目录

## 配置说明

1. 编辑 `Core/Inc/user_config.h`：
   - `DEMO_WIFI_SSID`
   - `DEMO_WIFI_PWD`
   - `ONENET_PROID`
   - `ONENET_DEVICE_NAME`
   - `ONENET_ACCESS_KEY`

2. 硬件连接检查：
   - DS18B20 #1：PA7
   - DS18B20 #2：PA5
   - 蜂鸣器：PA6（低电平触发）
   - ESP8266：TX → PA3，RX → PA2
   - OLED：I2C1 PB6/PB7

## 运行与使用

### 下位机

1. 使用 STM32CubeMX / Keil MDK 编译并烧录 `Core` 代码。
2. 上电后系统自动初始化：DS18B20、OLED、ESP8266。
3. 每秒读取温度并刷新 OLED。
4. 读取成功后通过 OneNET MQTT 上报温度。
5. 接收控制命令后执行蜂鸣器开/关。

### 上位机

- Qt 上位机程序位于 `demo0115/`，用于实时显示、历史查询、报警管理。
- 上位机通过 OneNET MQTT 订阅温度数据，并可下发控制指令。

## 控制指令

- 蜂鸣器开启：
  - `ALARM_ON`
  - JSON 格式包含 `"BeepSwitch":1`
- 蜂鸣器关闭：
  - `ALARM_OFF`
  - JSON 格式包含 `"BeepSwitch":0`

## 注意事项

- DS18B20 需要外接 4.7k 上拉电阻至 3.3V。
- 蜂鸣器为低电平触发，PA6 输出低电平时蜂鸣器响。
- ESP8266 初始化失败时，系统仍会继续本地采集与 OLED 显示，但无法上报 MQTT。
- 当前 OneNET MQTT 配置为 `mqtts.heclouds.com:1883`，可根据实际平台调整。

## 推荐扩展

- 添加离线缓存机制，MQTT 连接失效时保存温度数据
- 将上位机控制指令改为自定义 MQTT 主题，增强兼容性
- 增加阈值配置和自动报警逻辑
