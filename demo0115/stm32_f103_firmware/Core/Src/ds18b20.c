#include "ds18b20.h"
#include "app_config.h"

// 依赖 TIM4 1MHz 计数实现微秒延时（CubeMX 配置见 README）
extern TIM_HandleTypeDef htim4;

static void delay_us(uint16_t us)
{
    __HAL_TIM_SET_COUNTER(&htim4, 0);
    HAL_TIM_Base_Start(&htim4);
    while (__HAL_TIM_GET_COUNTER(&htim4) < us) { }
    HAL_TIM_Base_Stop(&htim4);
}

static inline void dq_low(void)
{
    HAL_GPIO_WritePin(DS18B20_GPIO_PORT, DS18B20_GPIO_PIN, GPIO_PIN_RESET);
}

static inline void dq_release_high(void)
{
    // 开漏输出 + 上拉：写 1 即释放（高电平由上拉提供）
    HAL_GPIO_WritePin(DS18B20_GPIO_PORT, DS18B20_GPIO_PIN, GPIO_PIN_SET);
}

static inline GPIO_PinState dq_read(void)
{
    return HAL_GPIO_ReadPin(DS18B20_GPIO_PORT, DS18B20_GPIO_PIN);
}

static uint8_t onewire_reset(void)
{
    // Reset pulse: low 480us, then release and sample presence
    dq_low();
    delay_us(480);
    dq_release_high();
    delay_us(70);
    uint8_t presence = (dq_read() == GPIO_PIN_RESET) ? 1 : 0;
    delay_us(410);
    return presence;
}

static void onewire_write_bit(uint8_t b)
{
    if (b) {
        dq_low();
        delay_us(6);
        dq_release_high();
        delay_us(64);
    } else {
        dq_low();
        delay_us(60);
        dq_release_high();
        delay_us(10);
    }
}

static uint8_t onewire_read_bit(void)
{
    uint8_t b;
    dq_low();
    delay_us(6);
    dq_release_high();
    delay_us(9);
    b = (dq_read() == GPIO_PIN_SET) ? 1 : 0;
    delay_us(55);
    return b;
}

static void onewire_write_byte(uint8_t data)
{
    for (int i = 0; i < 8; i++) {
        onewire_write_bit(data & 0x01);
        data >>= 1;
    }
}

static uint8_t onewire_read_byte(void)
{
    uint8_t data = 0;
    for (int i = 0; i < 8; i++) {
        data >>= 1;
        if (onewire_read_bit()) {
            data |= 0x80;
        }
    }
    return data;
}

void DS18B20_Init(void)
{
    // 释放总线为高
    dq_release_high();
}

HAL_StatusTypeDef DS18B20_ReadTemp_x10(int16_t *outTemp_x10)
{
    if (!outTemp_x10) return HAL_ERROR;

    // 1) Reset + Skip ROM + Convert T
    if (!onewire_reset()) return HAL_ERROR;
    onewire_write_byte(0xCC); // Skip ROM
    onewire_write_byte(0x44); // Convert T

    // DS18B20 12-bit 最大转换时间 750ms；这里简单等待 750ms
    // 若要更快可轮询读位判断完成（略）
    HAL_Delay(750);

    // 2) Reset + Skip ROM + Read Scratchpad
    if (!onewire_reset()) return HAL_ERROR;
    onewire_write_byte(0xCC);
    onewire_write_byte(0xBE);

    uint8_t tempL = onewire_read_byte();
    uint8_t tempH = onewire_read_byte();

    int16_t raw = (int16_t)((tempH << 8) | tempL);

    // DS18B20 默认 12-bit，LSB=0.0625°C
    // 转成 0.1°C：raw * 0.0625 * 10 = raw * 0.625
    // 用整数近似：temp_x10 = (raw * 5) / 8
    int32_t t = (int32_t)raw * 5;
    int16_t temp_x10 = (int16_t)(t / 8);

    *outTemp_x10 = temp_x10;
    return HAL_OK;
}

