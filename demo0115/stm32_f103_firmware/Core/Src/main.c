#include "main.h"
#include "stm32f1xx_hal.h"

#include "app_config.h"
#include "ds18b20.h"
#include "esp8266_at.h"

#include <stdio.h>
#include <string.h>

UART_HandleTypeDef huart1;
UART_HandleTypeDef huart2;
TIM_HandleTypeDef htim4;

static Esp8266 g_esp;

static uint8_t g_uart2_rx_byte;

static void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_TIM4_Init(void);

static void buzzer_set(bool on)
{
    // 低电平触发：响 = RESET，停 = SET
    HAL_GPIO_WritePin(BUZZER_GPIO_PORT, BUZZER_GPIO_PIN, on ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

// USART2 RX 完成回调：逐字节喂给 ESP 行缓冲
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2) {
        ESP_OnUartByte(&g_esp, g_uart2_rx_byte);
        HAL_UART_Receive_IT(&huart2, &g_uart2_rx_byte, 1);
    }
}

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_USART1_UART_Init();
    MX_USART2_UART_Init();
    MX_TIM4_Init();

    DS18B20_Init();
    buzzer_set(false);

    ESP_Init(&g_esp, &huart2);
    HAL_UART_Receive_IT(&huart2, &g_uart2_rx_byte, 1);

    uint32_t lastSampleMs = 0;
    uint32_t lastUploadMs = 0;
    int16_t lastTemp_x10 = 0;
    bool tempValid = false;

    while (1) {
        uint32_t now = HAL_GetTick();

        // 1) ESP 状态机（重连 + 解析 AT 回包）
        ESP_Task(&g_esp, now);

        // 2) 处理上位机指令（ALARM_ON/OFF）
        EspAppCmd cmd = ESP_PopAppCmd();
        if (cmd == ESP_APP_CMD_ALARM_ON) {
            buzzer_set(true);
        } else if (cmd == ESP_APP_CMD_ALARM_OFF) {
            buzzer_set(false);
        }

        // 3) 采样温度（每 1s）
        if (now - lastSampleMs >= TEMP_SAMPLE_PERIOD_MS) {
            lastSampleMs = now;
            int16_t t;
            if (DS18B20_ReadTemp_x10(&t) == HAL_OK) {
                lastTemp_x10 = t;
                tempValid = true;
            } else {
                tempValid = false;
            }
        }

        // 4) 上传温度（每 1s）
        if (now - lastUploadMs >= TEMP_UPLOAD_PERIOD_MS) {
            lastUploadMs = now;

            if (tempValid) {
                // 格式：Temp:25.5\r\n
                char payload[32];
                int16_t absT = (lastTemp_x10 < 0) ? (int16_t)(-lastTemp_x10) : lastTemp_x10;
                snprintf(payload, sizeof(payload), "Temp:%s%d.%d\r\n",
                         (lastTemp_x10 < 0) ? "-" : "",
                         absT / 10, absT % 10);
                ESP_SendTcpText(&g_esp, payload);
            } else {
                ESP_SendTcpText(&g_esp, "Temp:NaN\r\n");
            }
        }

        HAL_Delay(5);
    }
}

// =========================
// 以下外设初始化建议由 CubeMX 生成
// 这里给出“可编译”的最小实现，便于你直接跑通逻辑
// =========================

static void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI_DIV2;
    RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL16; // 8MHz/2*16 = 64MHz（若要 72MHz，请改用 HSE 或调整）
    HAL_RCC_OscConfig(&RCC_OscInitStruct);

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                                |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2);
}

static void MX_TIM4_Init(void)
{
    __HAL_RCC_TIM4_CLK_ENABLE();
    htim4.Instance = TIM4;
    htim4.Init.Prescaler = 64 - 1; // 这里按 64MHz 估算 => 1MHz（若你的 SYSCLK=72MHz，请改为 72-1）
    htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim4.Init.Period = 0xFFFF;
    htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    HAL_TIM_Base_Init(&htim4);
}

static void MX_USART2_UART_Init(void)
{
    __HAL_RCC_USART2_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    // PA2(TX) / PA3(RX) 由 CubeMX 配置更可靠；这里省略 GPIO 初始化细节
    huart2.Instance = USART2;
    huart2.Init.BaudRate = 115200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;
    HAL_UART_Init(&huart2);

    HAL_NVIC_SetPriority(USART2_IRQn, 1, 0);
    HAL_NVIC_EnableIRQ(USART2_IRQn);
}

static void MX_USART1_UART_Init(void)
{
    // 可选调试串口；如不用可留空或交给 CubeMX
    __HAL_RCC_USART1_CLK_ENABLE();
    huart1.Instance = USART1;
    huart1.Init.BaudRate = 115200;
    huart1.Init.WordLength = UART_WORDLENGTH_8B;
    huart1.Init.StopBits = UART_STOPBITS_1;
    huart1.Init.Parity = UART_PARITY_NONE;
    huart1.Init.Mode = UART_MODE_TX_RX;
    huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart1.Init.OverSampling = UART_OVERSAMPLING_16;
    HAL_UART_Init(&huart1);
}

static void MX_GPIO_Init(void)
{
    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // PA6 蜂鸣器：推挽输出，默认高电平（不响）
    GPIO_InitStruct.Pin = BUZZER_GPIO_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(BUZZER_GPIO_PORT, &GPIO_InitStruct);
    HAL_GPIO_WritePin(BUZZER_GPIO_PORT, BUZZER_GPIO_PIN, GPIO_PIN_SET);

    // PA7 DS18B20：开漏输出 + 上拉
    GPIO_InitStruct.Pin = DS18B20_GPIO_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(DS18B20_GPIO_PORT, &GPIO_InitStruct);
    HAL_GPIO_WritePin(DS18B20_GPIO_PORT, DS18B20_GPIO_PIN, GPIO_PIN_SET);
}

void USART2_IRQHandler(void)
{
    HAL_UART_IRQHandler(&huart2);
}

