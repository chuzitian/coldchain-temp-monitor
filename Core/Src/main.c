/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stm32f1xx.h" 
#include "stdio.h"
#include "string.h"
#include "esp_8266.h"
#include "user_config.h"
#include "delay.h"
#include "ds18b20.h"
#include "beep.h"
#include "onenet_mqtt.h"
#include "ssd1306.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
// USART1 (Direct Serial) RX Buffer
uint8_t uart1_rx_buf[128];
uint8_t uart1_rx_buf_len = 0;
uint8_t uart1_rx_buf_finish = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_TIM4_Init();
  MX_I2C1_Init();
  MX_I2C2_Init();
  /* USER CODE BEGIN 2 */
  // 开机鸣叫 200ms 验证蜂鸣器硬件和逻辑
  BEEP_On();
  HAL_Delay(200);
  BEEP_Off();

  printf("\r\n[BOOT] STM32F103C8T6 + ESP8266 + DS18B20 + BEEP\r\n");

  /* SSD1306 OLED：I2C1 PB6/PB7；若屏接 I2C2 则改为 OLED_Init(&hi2c2) */
  OLED_Init(&hi2c1);

  // DS18B20：两路独立线
  DS18B20_Bus ds1 = {GPIOA, GPIO_PIN_7}; // 000001
  DS18B20_Bus ds2 = {GPIOA, GPIO_PIN_5}; // 000002

  if (DS18B20_InitBus(&ds1) != 0)
  {
    printf("[DS18B20] 000001 not detected on PA7 (check 4.7k pull-up)\r\n");
  }
  else
  {
    printf("[DS18B20] 000001 detected\r\n");
  }

  if (DS18B20_InitBus(&ds2) != 0)
  {
    printf("[DS18B20] 000002 not detected on PA5 (check 4.7k pull-up)\r\n");
  }
  else
  {
    printf("[DS18B20] 000002 detected\r\n");
  }

  // 初始化 ESP8266 并连接 WiFi（限制重试次数，避免网络问题阻塞到温度/OLED主循环）
  uint8_t esp_ok = 0U;
  for (uint8_t i = 0; i < 3U; i++)
  {
    if (esp_8266_init() == ESP_8266_EOK)
    {
      esp_ok = 1U;
      break;
    }
    HAL_Delay(1000);
    printf("[ESP8266] init retry...\r\n");
  }
  if (esp_ok)
  {
    printf("[ESP8266] init ok\r\n");
  }
  else
  {
    printf("[ESP8266] init failed, continue local temp/OLED only\r\n");
  }

  if (esp_ok)
  {
    OneNET_MQTT_Init();
  }

#if 0 /* TCP 上位机：未使用 */
  while (esp_8266_connect_tcp_server(DEMO_TCP_SERVER_IP, DEMO_TCP_SERVER_PORT) != ESP_8266_EOK)
  {
    HAL_Delay(1000);
    printf("[ESP8266] TCP connect retry...\r\n");
  }
  printf("[ESP8266] TCP connected %s:%s\r\n", DEMO_TCP_SERVER_IP, DEMO_TCP_SERVER_PORT);
#endif

  // Enable USART1 (Direct Serial) Receive to Idle
  HAL_UARTEx_ReceiveToIdle_IT(&huart1, uart1_rx_buf, sizeof(uart1_rx_buf) - 1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  uint32_t last_tick = HAL_GetTick();
  int16_t temp1_x10 = 0;
  int16_t temp2_x10 = 0;
  /* 上电后立即读一次并刷新 OLED（否则要等 while 里首帧 1s 才更新） */
  {
    uint8_t ok1 = (DS18B20_ReadTemp_x10_Bus(&ds1, &temp1_x10) == 0) ? 1U : 0U;
    uint8_t ok2 = (DS18B20_ReadTemp_x10_Bus(&ds2, &temp2_x10) == 0) ? 1U : 0U;
    OLED_ShowTemps(temp1_x10, temp2_x10, ok1, ok2);
  }

  while (1)
  {


    // 每 1 秒读取并上传一次温度
    if (HAL_GetTick() - last_tick >= 1000)
    {
      last_tick = HAL_GetTick();

      uint8_t ok1 = (DS18B20_ReadTemp_x10_Bus(&ds1, &temp1_x10) == 0) ? 1U : 0U;
      uint8_t ok2 = (DS18B20_ReadTemp_x10_Bus(&ds2, &temp2_x10) == 0) ? 1U : 0U;

      if (ok1)
      {
        int16_t abs_x10 = (temp1_x10 >= 0) ? temp1_x10 : (int16_t)(-temp1_x10);
        char tx[48];
        if (temp1_x10 < 0)
        {
          sprintf(tx, "000001 Temp:-%d.%d\r\n", abs_x10 / 10, abs_x10 % 10);
        }
        else
        {
          sprintf(tx, "000001 Temp:%d.%d\r\n", abs_x10 / 10, abs_x10 % 10);
        }
        printf("%s", tx);
      }
      else
      {
        printf("[DS18B20] 000001 read failed\r\n");
      }

      if (ok2)
      {
        int16_t abs_x10 = (temp2_x10 >= 0) ? temp2_x10 : (int16_t)(-temp2_x10);
        char tx[48];
        if (temp2_x10 < 0)
        {
          sprintf(tx, "000002 Temp:-%d.%d\r\n", abs_x10 / 10, abs_x10 % 10);
        }
        else
        {
          sprintf(tx, "000002 Temp:%d.%d\r\n", abs_x10 / 10, abs_x10 % 10);
        }
        printf("%s", tx);
      }
      else
      {
        printf("[DS18B20] 000002 read failed\r\n");
      }

      /* OneNET：两路都成功则一条 MQTT 带 Temp+Temp2；仅一路成功则单属性上报 */
      if (ok1 && ok2)
      {
        OneNET_MQTT_Publish_Temps_x10(temp1_x10, temp2_x10);
      }
      else if (ok1)
      {
        OneNET_MQTT_Publish_Temp_x10(temp1_x10);
      }
      else if (ok2)
      {
        OneNET_MQTT_Publish_Temp2_x10(temp2_x10);
      }

      OLED_ShowTemps(temp1_x10, temp2_x10, ok1, ok2);
    }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    
    // 1. Process commands from USART1 (Direct Serial from PC)
    if (uart1_rx_buf_finish) {
      uart1_rx_buf[uart1_rx_buf_len] = '\0';
      if (strstr((const char *)uart1_rx_buf, "ALARM_ON") != NULL) {
        BEEP_On();
        printf("[CMD] Serial: ALARM_ON\r\n");
      } else if (strstr((const char *)uart1_rx_buf, "ALARM_OFF") != NULL) {
        BEEP_Off();
        printf("[CMD] Serial: ALARM_OFF\r\n");
      }
      uart1_rx_buf_finish = 0;
      HAL_UARTEx_ReceiveToIdle_IT(&huart1, uart1_rx_buf, sizeof(uart1_rx_buf) - 1);
    }

    // 2. Process commands from USART2 (WiFi/MQTT/TCP)
    uint8_t *rx = esp_8266_uart_rx_get_frame();
    if (rx != NULL) {
      // 这里的 rx 是 WiFi 模块收到的原始数据，包含 MQTT 推送的消息内容
      // 兼容多种格式：
      // 1) 原始指令: "ALARM_ON"
      // 2) 物模型设置: "\"BeepSwitch\":1" 或 "\"BeepSwitch\": 1"
      if (strstr((const char *)rx, "ALARM_ON") != NULL || 
          strstr((const char *)rx, "BeepSwitch\":1") != NULL ||
          strstr((const char *)rx, "BeepSwitch\": 1") != NULL) {
        BEEP_On();
        printf("[CMD] BEEP ON\r\n");
      } else if (strstr((const char *)rx, "ALARM_OFF") != NULL || 
                 strstr((const char *)rx, "BeepSwitch\":0") != NULL ||
                 strstr((const char *)rx, "BeepSwitch\": 0") != NULL) {
        BEEP_Off();
        printf("[CMD] BEEP OFF\r\n");
      }
      esp_8266_uart_rx_buf_reset();
    }
    HAL_Delay(10);
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
