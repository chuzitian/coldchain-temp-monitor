## STM32F103C8T6 + ESP8266 + DS18B20 + 蜂鸣器（TCP Client）固件

本目录是一套基于 **STM32CubeMX + HAL** 的参考固件代码，满足你的需求：

- DS18B20：PA7 单总线，1s 采样一次，保留 1 位小数
- 蜂鸣器：PA6 输出，**低电平触发**（输出低持续响，输出高停止）
- ESP8266：USART2（PA2/PA3）115200，Station + TCP Client
- 上报：每 1s 发送 `Temp:25.5\r\n`
- 指令：接收 `ALARM_ON\r\n` / `ALARM_OFF\r\n` 控制蜂鸣器保持状态
- 断线重连：WiFi/TCP 断开后自动重连

> 注意：ESP8266 通过 AT 命令工作；你的上位机需要是 TCP Server，且允许持续连接与收发。

---

### CubeMX 配置要点（关键）

#### 时钟
- HSE/HSI 均可；只要最终 `SYSCLK=72MHz`（常用配置）。

#### GPIO
- **PA7 (DS18B20 DQ)**：
  - GPIO Mode：**Output Open Drain**（开漏）
  - Pull-up：**Pull-up**（推荐外接 4.7k 上拉到 3.3V；内部上拉也可但稳定性略差）
  - Speed：High
- **PA6 (蜂鸣器)**：
  - GPIO Mode：Output Push-Pull
  - Pull：No pull
  - 初始输出：**High**（默认不响）

#### USART2（连接 ESP8266）
- Asynchronous
- Baud：115200，8N1
- 使能 RX 中断（NVIC）

#### USART1（可选调试串口）
- Asynchronous
- Baud：115200，8N1
- 用于 printf 打印（可选）

#### TIM4（用于微秒延时，DS18B20 时序）
- Prescaler：`72-1`（72MHz / 72 = 1MHz）
- Counter Period：`0xFFFF`
- 仅用于 `delay_us()`，不需要中断

---

### 代码文件说明

- `Core/Inc/app_config.h`：WiFi / TCP Server IP/Port / 采样周期等宏配置
- `Core/Inc/ds18b20.h`、`Core/Src/ds18b20.c`：DS18B20 驱动（1-wire bit-bang）
- `Core/Inc/esp8266_at.h`、`Core/Src/esp8266_at.c`：ESP8266 AT 驱动（初始化、重连、发送、行解析）
- `Core/Src/main.c`：主循环（1s 采样 + 上报 + 指令处理）

---

### 集成方式（推荐）

1. 用 CubeMX 新建 STM32F103C8T6 工程，按“CubeMX 配置要点”配置外设。
2. 生成 Keil 工程。
3. 将本目录 `Core/Inc`、`Core/Src` 下的文件复制/覆盖到你的工程对应目录。
4. `main.c` 中把 `huart1/huart2/htim4` 的句柄名对齐（CubeMX 默认就是这些）。
5. 编译下载。

---

### 调试注意事项

- **ESP8266 固件版本差异**：不同 AT 固件回包略有差别；本驱动按常见 `OK/ERROR/WIFI DISCONNECT/CLOSED/+IPD` 规则解析。
- **供电与电平**：ESP8266 必须 3.3V 供电且电流足（峰值 300mA+），串口电平必须 3.3V。
- **DS18B20 上拉**：强烈建议外接 4.7k 上拉到 3.3V，提高稳定性。
- **TCP Server**：确保上位机服务端能保持连接，且不会因心跳缺失主动断开（必要时可加心跳）。

